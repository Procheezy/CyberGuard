// CyberGuard | CPSC 362 | Student: Dylan Prochazka
#include "Security.h"
// Helper functions used only inside this file.
namespace {
// Count characters until the ending null character is reached.
int length(const char* s) { int n=0; while(s[n]) ++n; return n; }
// Convert an uppercase ASCII letter to lowercase for comparisons.
char lower(char c) { return c>='A'&&c<='Z' ? char(c+32) : c; }
// Check whether the sample contains a listed pattern, ignoring letter case.
bool contains(const char* s,const char* needle) {
    // Try matching the pattern at every possible starting position in the sample.
    for(int i=0;s[i];++i){ int j=0; while(needle[j]&&s[i+j]&&lower(s[i+j])==needle[j]) ++j; if(!needle[j]) return true; }
    // Report failure if no valid password could be generated.
    return false;
}
// Check whether the entire sample matches a listed lowercase password.
bool equal(const char* a,const char* b) { int i=0; while(a[i]&&b[i]&&lower(a[i])==b[i]) ++i; return !a[i]&&!b[i]; }
// Return a number for uppercase, lowercase, digits, or other characters.
int category(char c){ if(c>='A'&&c<='Z') return 0; if(c>='a'&&c<='z') return 1; if(c>='0'&&c<='9') return 2; return 3; }
}
// Convert the numeric score into an easy-to-read strength rating.
const char* Analysis::rating() const {
    // Do not give a strength rating to invalid input.
    if(!valid) return "Invalid";
    if(score<20) return "Very weak";
    if(score<40) return "Weak";
    if(score<60) return "Fair";
    if(score<80) return "Strong";
    return "Very strong";
}
// Check the sample password and return its results.
Analysis PasswordAnalyzer::analyze(const char* sample) {
    // Start with empty results and reject a missing input pointer.
    Analysis a{}; if(!sample) return a;
    // Reject samples outside the allowed length of 1 to 128 characters.
    a.length=length(sample); if(a.length<1||a.length>128) return a;
    // Check each character and reject characters outside printable ASCII.
    for(int i=0;i<a.length;++i){ unsigned char c=sample[i]; if(c<32||c>126) return a;
        // Record which character groups appear. Spaces do not count as symbols.
        switch(category(char(c))){case 0:a.upper=true;break;case 1:a.lower=true;break;case 2:a.digit=true;break;default: if(c!=' ') a.symbol=true;}
        // Flag four matching characters in a row, ignoring letter case.
        if(i>=3&&lower(sample[i])==lower(sample[i-1])&&lower(sample[i])==lower(sample[i-2])&&lower(sample[i])==lower(sample[i-3])) a.pattern=true;
    }
    // Mark the sample as valid once all characters have been checked.
    a.valid=true;
    // Small built-in list of common passwords, not a complete leaked-password database.
    const char* common[]={"password","password123","123456","12345678","123456789","qwerty","admin","letmein","welcome","iloveyou","abc123","111111"};
    // Flag an exact match from the common-password list.
    for(auto p:common) if(equal(sample,p)) a.common=true;
    // List predictable words and sequences to look for inside the sample.
    const char* patterns[]={"password","qwerty","1234","abcd","4321","dcba","0000","1111","letmein"};
    // Flag the sample if it contains any listed pattern.
    for(auto p:patterns) if(contains(sample,p)) a.pattern=true;
    // Count how many of the four character groups are present.
    int kinds=int(a.upper)+int(a.lower)+int(a.digit)+int(a.symbol);
    // Award four points per character and per group, up to 100 points.
    a.score= a.length*4 + kinds*4; if(a.score>100) a.score=100;
    // Limit very short passwords to a very weak score.
    if(a.length<8&&a.score>19) a.score=19;
    // Limit passwords shorter than 15 characters to a fair score or lower.
    else if(a.length<15&&a.score>59) a.score=59;
    // Limit passwords with predictable patterns to a weak score or lower.
    if(a.pattern&&a.score>39) a.score=39;
    // Limit known common passwords to a score of 10 or lower.
    if(a.common&&a.score>10) a.score=10;
    // Return the finished analysis to the interface.
    return a;
}
// Generate a password using the selected settings and supplied random-byte function.
bool PasswordGenerator::generate(const Settings& s,char* out,RandomBytes random){
    // Stop if no output buffer was provided.
    if(!out) return false;
    // Clear the output buffer so old passwords are not returned.
    for(int i=0;i<65;++i) out[i]=0;
    // Check the allowed length and make sure a randomness provider is available.
    if(s.length<16||s.length>64||!random) return false;
    // Define the available characters for each of the four groups.
    const char* sets[]={"ABCDEFGHIJKLMNOPQRSTUVWXYZ","abcdefghijklmnopqrstuvwxyz","0123456789","!@#$%^&*()-_=+[]{}:,.?"};
    // Prepare the character pool and track which groups the user selected.
    bool enabled[]={s.upper,s.lower,s.digit,s.symbol}; char pool[96]; int count=0,required=0;
    // Add only enabled groups to the pool and mark each required group with a bit.
    for(int i=0;i<4;++i) if(enabled[i]){required|=1<<i;for(int j=0;sets[i][j];++j)pool[count++]=sets[i][j];}
    // Stop if the user did not select any character groups.
    if(!count) return false;
    // Reject biased byte values; reject candidates missing a selected class.
    // Find the largest multiple of the pool size that fits in 256 possible byte values.
    int limit=256-256%count;
    // Try up to 128 candidates so every selected group appears at least once.
    for(int attempt=0;attempt<128;++attempt){int seen=0;
        // Choose one random character for each position in the password.
        for(int i=0;i<s.length;++i){unsigned char byte=0; int tries=0;
            // Reject extra byte values to avoid favoring certain characters; stop if randomness fails.
            do {if(++tries>1024||!random(&byte,1)){for(int j=0;j<65;++j)out[j]=0;return false;}}while(byte>=limit);
            // Select a character from the pool and record its group.
            out[i]=pool[byte%count]; seen|=1<<category(out[i]);
        }
        // Accept the password only if all selected groups appear, then end the string.
        if(seen==required){out[s.length]=0;return true;}
    }
    for(int i=0;i<65;++i)out[i]=0;
    // Report failure if no valid password could be generated.
    return false;
}
