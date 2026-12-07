// CyberGuard | CPSC 362 | Student: Dylan Prochazka
// Load the password analyzer and generator so they can be tested.
#include "../src/Security.h"
// These libraries let us print results and work with text.
#include <cstdio>
#include <cstring>
// Use Windows security libraries when running the tests on Windows.
#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#else
// Use Linux system functions when running the tests on Linux.
#include <sys/random.h>
#include <cerrno>
#endif
// Keep track of how many tests fail.
int fails=0;
// Print the test ID, result, and description. Add one to the failure count if it fails.
void test(const char* id,const char* desc,bool pass){std::printf("%s\t%s\t%s\n",id,pass?"PASS":"FAIL",desc);if(!pass)++fails;}
#ifdef _WIN32
// Ask Windows for secure random bytes and return true if the request succeeds.
bool rng(unsigned char* p,unsigned n){return BCryptGenRandom(nullptr,p,n,BCRYPT_USE_SYSTEM_PREFERRED_RNG)==0;}
#else
// Ask Linux for secure random bytes until the requested amount has been filled.
// Retry if the request is interrupted; return false if another error occurs.
bool rng(unsigned char* p,unsigned n){while(n){auto r=getrandom(p,n,0);if(r<0){if(errno==EINTR)continue;return false;}if(!r)return false;p+=r;n-=r;}return true;}
#endif
// Simulate a random number provider that always fails.
bool bad(unsigned char*,unsigned){return false;}
// Simulate a provider that always returns 255 to test repeated rejected bytes.
bool constant(unsigned char* p,unsigned n){while(n--)*p++=255;return true;}
// Run all 17 automated tests when the test program starts.
int main(){
    // TC-01: Make sure a common password is detected and scores no higher than 10.
    auto a=PasswordAnalyzer::analyze("Password123");test("TC-01","Common password is capped at 10",a.valid&&a.common&&a.pattern&&a.score<=10);
    // TC-02: Check that a long sample with all four character types scores at least 80.
    a=PasswordAnalyzer::analyze("Q7m!vR2@zL9#pT6$xN");test("TC-02","Long mixed sample scores at least 80",a.valid&&a.score>=80&&!a.pattern&&a.upper&&a.lower&&a.digit&&a.symbol);
    // TC-03: Make sure an empty password is rejected.
    test("TC-03","Empty input rejected",!PasswordAnalyzer::analyze("").valid);
    // TC-04 and TC-05: Check the input length limit. A 129-character sample must fail, but 128 must pass.
    // A zero at the end marks where the C-style string ends.
    char big[130];std::memset(big,'x',129);big[129]=0;test("TC-04","129 characters rejected",!PasswordAnalyzer::analyze(big).valid);big[128]=0;test("TC-05","128 characters accepted",PasswordAnalyzer::analyze(big).valid);
    // TC-06: Reject a sample containing a tab, which is a control character.
    test("TC-06","Control character rejected",!PasswordAnalyzer::analyze("hello\tworld").valid);
    // TC-07: Make sure a short password cannot score higher than 19.
    a=PasswordAnalyzer::analyze("tiny");test("TC-07","Short sample capped at 19",a.valid&&a.score<=19);
    // TC-08: Check that repeated patterns are detected and the score is limited to 39.
    a=PasswordAnalyzer::analyze("aaaaZZZZ9999xyzABC");test("TC-08","Repeated pattern capped at 39",a.pattern&&a.score<=39);
    // TC-09: Allow spaces without counting them as special characters.
    a=PasswordAnalyzer::analyze("a b c");test("TC-09","Space allowed but not a symbol",a.valid&&!a.symbol);
    // Create a buffer for up to 64 characters plus the ending zero.
    // Start with a length of 16 and turn on all four character groups.
    char out[65]{};Settings s{16,true,true,true,true}; bool ok=true;
    // Generate 100 passwords to check that each has the correct length and all four character types.
    // Stop early if generation fails or a password does not meet the settings.
    for(int i=0;i<100;++i){if(!PasswordGenerator::generate(s,out,rng)){ok=false;break;}a=PasswordAnalyzer::analyze(out);if(std::strlen(out)!=16||!a.upper||!a.lower||!a.digit||!a.symbol){ok=false;break;}}
    // TC-10: Report whether all 100 generated samples met the requirements.
    test("TC-10","100 generated samples: length 16 and all four classes",ok);
    // TC-11: Generate a 64-character password using only numbers and check every character.
    s={64,false,false,true,false};ok=PasswordGenerator::generate(s,out,rng)&&std::strlen(out)==64;for(int i=0;ok&&i<64;++i)ok=out[i]>='0'&&out[i]<='9';test("TC-11","64 characters: numbers only",ok);
    // TC-12: Make sure generation fails when all character groups are turned off and no password is returned.
    s={16,false,false,false,false};test("TC-12","All character groups disabled rejected",!PasswordGenerator::generate(s,out,rng)&&!out[0]);
    // TC-13 and TC-14: Check that lengths below 16 and above 64 are rejected.
    s={15,true,true,true,true};test("TC-13","Length 15 rejected",!PasswordGenerator::generate(s,out,rng));s.length=65;test("TC-14","Length 65 rejected",!PasswordGenerator::generate(s,out,rng));
    // TC-15: Simulate a random number failure and make sure no password is returned.
    s.length=20;test("TC-15","RNG failure produces no password",!PasswordGenerator::generate(s,out,bad)&&!out[0]);
    // TC-16: Make sure repeated rejected random bytes do not cause the program to loop forever.
    test("TC-16","Repeated rejected random bytes terminate safely",!PasswordGenerator::generate(s,out,constant)&&!out[0]);
    // TC-17: Check that a predictable sequence is detected and the score is limited to 39.
    a=PasswordAnalyzer::analyze("abcdefghijklmnop1234");test("TC-17","Sequential pattern detected",a.pattern&&a.score<=39);
    // Print the total number of passed tests.
    // Return 0 when all tests pass, or 1 when at least one test fails.
    std::printf("SUMMARY\t%d/17 passed\n",17-fails);return fails?1:0;
}
