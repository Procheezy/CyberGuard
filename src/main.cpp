// CyberGuard | CPSC 362 | Student: Dylan Prochazka
// Include the Windows functions used to create the graphical interface.
#include "WinApi.h"
// Include the password analyzer and generator.
#include "Security.h"
// Keep these variables and helper functions private to this file.
namespace {
// Store the main window and the controls, such as buttons and text boxes.
HINSTANCE instance; HWND window, controls[64], sample, result, lenBox, generated, checks[4];
// Keep track of the font, number of page controls, and password visibility.
HFONT font; int count=0; bool revealed=false;
// Store up to 64 password characters plus the ending null character.
char generatedText[65];
// Give each navigation button and action its own ID.
enum { ANALYZER=101, GENERATOR, TIPS, ABOUT, ANALYZE=201, REVEAL, CLEAR, GENERATE, COPY, WIPE };
// Add text to the end of an existing character array.
void append(char* dest,const char* src){int i=0;while(dest[i])++i;while(*src)dest[i++]=*src++;dest[i]=0;}
// Convert a nonnegative number into text so it can be shown on the screen.
void number(char* out,int value){char tmp[12];int i=0;do{tmp[i++]=char('0'+value%10);value/=10;}while(value);while(i)*out++=tmp[--i];*out=0;}
// Overwrite a character buffer with zeros. This does not clear every copy in memory.
void wipe(char* p,int n){volatile char* v=p;while(n--)*v++=0;}
// Ask Windows for secure random bytes and return true if it succeeds.
bool randomBytes(unsigned char* p,unsigned int n){return BCryptGenRandom(nullptr,p,n,BCRYPT_USE_SYSTEM_PREFERRED_RNG)==0;}
// Create a control using the given position, size, text, and ID.
HWND add(const char* type,const char* text,DWORD style,int x,int y,int w,int h,int id=0,bool page=true){
    // Create the control as a visible child of the main window.
    HWND c=CreateWindowExA(0,type,text,WS_CHILD|WS_VISIBLE|style,x,y,w,h,window,(HMENU)(long long)id,instance,nullptr);
    // Set the font and remember page controls so they can be removed later.
    SendMessageA(c,WM_SETFONT,(WPARAM)font,1);if(page&&count<64)controls[count++]=c;return c;
}
// Create a text label to display information.
HWND label(const char* t,int x,int y,int w=600,int h=26){return add("STATIC",t,0,x,y,w,h);}
// Create a clickable button that can receive keyboard focus.
HWND button(const char* t,int x,int y,int w,int id){return add("BUTTON",t,WS_TABSTOP,x,y,w,32,id);}
// Remove the current page controls and clear the stored generated password.
void reset(){for(int i=0;i<count;++i)DestroyWindow(controls[i]);count=0;wipe(generatedText,65);revealed=false;sample=result=lenBox=generated=nullptr;}
// Switch to the selected page after clearing the old page.
void page(int which){reset();
    // Build the password analyzer page.
    if(which==ANALYZER){label("Password analyzer",28,84);label("Use a sample, not a real account password. Analysis stays local.",28,114);
        // Create a masked password input box and limit the amount of text entered.
        sample=add("EDIT","",WS_TABSTOP|WS_BORDER|ES_PASSWORD|ES_AUTOHSCROLL,28,149,492,31);SendMessageA(sample,EM_SETLIMITTEXT,129,0);
        // Add buttons to reveal, analyze, or clear the sample password.
        button("Show / hide",530,149,122,REVEAL);button("Analyze",28,192,125,ANALYZE);button("Clear",164,192,125,CLEAR);
        // Create a read-only results box and place the cursor in the input box.
        result=add("EDIT","Enter a sample and select Analyze.",WS_BORDER|ES_MULTILINE|ES_READONLY,28,242,624,220);SetFocus(sample);
    // Build the generator page with a default length of 20.
    } else if(which==GENERATOR){label("Password generator",28,84);label("Length (16 to 64)",28,118,180);lenBox=add("EDIT","20",WS_TABSTOP|WS_BORDER,220,115,80,28);SendMessageA(lenBox,EM_SETLIMITTEXT,8,0);
        // Create four character-group checkboxes and check them by default.
        const char* names[]={"Uppercase letters","Lowercase letters","Numbers","Special characters"};for(int i=0;i<4;++i){checks[i]=add("BUTTON",names[i],WS_TABSTOP|BS_AUTOCHECKBOX,28+(i%2)*290,156+(i/2)*34,270,28);SendMessageA(checks[i],BM_SETCHECK,BST_CHECKED,0);}
        // Add the buttons for generating, copying, and clearing a password.
        button("Generate",28,236,130,GENERATE);button("Copy",169,236,110,COPY);button("Clear",290,236,110,WIPE);
        // Create a read-only output box and display a clipboard warning.
        generated=add("EDIT","",WS_BORDER|ES_READONLY|ES_AUTOHSCROLL,28,282,624,32);result=label("Clipboard contents may be retained by Windows or other apps.",28,332,624,64);
    // Show security advice on the tips page.
    } else if(which==TIPS){label("Security tips",28,84);label("1. Use long, unique passwords for each account.\r\n\r\n2. Avoid predictable words, sequences and personal information.\r\n\r\n3. Use a trusted password manager and enable multifactor authentication.\r\n\r\n4. Treat strength scores as estimates, not guarantees.\r\n\r\n5. Avoid pasting real passwords into unfamiliar tools.",28,125,624,280);
    // Show information about the project on the About page.
    } else {label("CyberGuard 1.0",28,84);label("Password Security Analyzer | C++17 | Windows desktop\r\n\r\nCPSC 362 - Foundations of Software Engineering\r\nCalifornia State University, Fullerton | Fall 2026\r\nStudent: Dylan Prochazka\r\nInstructor: Mehdi Peiravi\r\n\r\nNo network or password file storage.\r\nBuilt-in pattern list is limited; ratings are estimates only.",28,125,624,300);}
}
// Read the sample password, analyze it, and clear the temporary input buffer.
void analyze(){char input[130]={};GetWindowTextA(sample,input,130);Analysis a=PasswordAnalyzer::analyze(input);wipe(input,130);
    // Stop and show an error if the password is empty, too long, or unsupported.
    if(!a.valid){SetWindowTextA(result,"Invalid input. Enter 1 to 128 printable ASCII characters.");return;}
    // Build the results text, including the score and a 20-character strength bar.
    char text[1024]={},n[16];append(text,"Estimated strength: ");append(text,a.rating());append(text,"  |  Score: ");number(n,a.score);append(text,n);append(text," / 100\r\n[");for(int i=0;i<20;++i)append(text,i<a.score/5?"#":"-");append(text,"]\r\nLength: ");number(n,a.length);append(text,n);append(text,"\r\nCharacter types: ");
    // List the types of characters found in the sample.
    if(a.upper)append(text,"Uppercase  ");if(a.lower)append(text,"Lowercase  ");if(a.digit)append(text,"Numbers  ");if(a.symbol)append(text,"Symbols  ");append(text,"\r\n");
    // Add warnings and advice based on the weaknesses found.
    if(a.common)append(text,"Common password detected. Choose a different password.\r\n");if(a.pattern)append(text,"Predictable pattern detected. Avoid repeated or sequential text.\r\n");if(a.length<15)append(text,"Use at least 15 characters where possible.\r\n");if(!a.common&&!a.pattern)append(text,"No listed pattern found; this is not a guarantee.\r\n");append(text,"Use a unique password, a password manager and MFA.\r\n");
    // Display the completed analysis in the results box.
    SetWindowTextA(result,text);
}
// Read the requested length and check that it contains only digits.
void generate(){char text[10]={};GetWindowTextA(lenBox,text,10);int length=0;bool valid=text[0]!=0;for(int i=0;text[i];++i){if(text[i]<'0'||text[i]>'9'||length>64){valid=false;break;}length=length*10+text[i]-'0';}
    // Read the four checkboxes and store the selected generator settings.
    Settings s{length,SendMessageA(checks[0],BM_GETCHECK,0,0)==BST_CHECKED,SendMessageA(checks[1],BM_GETCHECK,0,0)==BST_CHECKED,SendMessageA(checks[2],BM_GETCHECK,0,0)==BST_CHECKED,SendMessageA(checks[3],BM_GETCHECK,0,0)==BST_CHECKED};
    // Clear the old password, generate a new one, or display an error if generation fails.
    wipe(generatedText,65);SetWindowTextA(generated,"");if(!valid||!PasswordGenerator::generate(s,generatedText,randomBytes)){SetWindowTextA(result,"Enter a length from 16 to 64 and select at least one class. RNG failure is also possible.");return;}SetWindowTextA(generated,generatedText);SetWindowTextA(result,"Generated locally using Windows secure randomness. Copy only if needed.");
}
// Copy the generated password to the Windows clipboard if one is available.
void copy(){if(!generatedText[0]){SetWindowTextA(result,"Generate a password first.");return;}int n=0;while(generatedText[n])++n;HGLOBAL mem=GlobalAlloc(GMEM_MOVEABLE,n+1);if(!mem){SetWindowTextA(result,"Clipboard allocation failed.");return;}char* p=(char*)GlobalLock(mem);if(!p){GlobalFree(mem);return;}for(int i=0;i<=n;++i)p[i]=generatedText[i];GlobalUnlock(mem);bool ok=false;if(OpenClipboard(window)){if(EmptyClipboard()&&SetClipboardData(CF_TEXT,mem))ok=true;CloseClipboard();}if(!ok)GlobalFree(mem);SetWindowTextA(result,ok?"Copied. Clear clipboard history separately if enabled.":"Clipboard unavailable.");}
// Handle messages from Windows, including button clicks and closing the app.
LRESULT CALLBACK procedure(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    // Set up the main window and choose the font when the application starts.
    if(msg==WM_CREATE){window=hwnd;font=CreateFontA(-18,0,0,0,400,0,0,0,1,0,0,0,0,"Segoe UI");
        // Add the title that stays visible on every page.
        add("STATIC","CyberGuard  |  Local password security",0,28,12,624,26,0,false);
        // Create the four navigation buttons and open the analyzer first.
        const char* nav[]={"Analyzer","Generator","Security tips","About"};for(int i=0;i<4;++i)add("BUTTON",nav[i],WS_TABSTOP,28+i*158,43,148,32,ANALYZER+i,false);page(ANALYZER);return 0;}
    // Use the button ID to decide which action to perform, such as analyze or copy.
    if(msg==WM_COMMAND){switch(LOWORD(wp)){case ANALYZER:case GENERATOR:case TIPS:case ABOUT:page(LOWORD(wp));break;case ANALYZE:analyze();break;case REVEAL:revealed=!revealed;SendMessageA(sample,EM_SETPASSWORDCHAR,revealed?0:'*',0);UpdateWindow(sample);break;case CLEAR:SetWindowTextA(sample,"");SetWindowTextA(result,"Enter a sample and select Analyze.");break;case GENERATE:generate();break;case COPY:copy();break;case WIPE:wipe(generatedText,65);SetWindowTextA(generated,"");SetWindowTextA(result,"Cleared application output; clipboard is unchanged.");break;}return 0;}
    // Clear the generated password, release the font, and stop the message loop.
    if(msg==WM_DESTROY){wipe(generatedText,65);DeleteObject(font);PostQuitMessage(0);return 0;}return DefWindowProcA(hwnd,msg,wp,lp);
}
// Register the window class and tell Windows which function handles its messages.
int run(){instance=GetModuleHandleA(nullptr);WNDCLASSA wc{};wc.lpfnWndProc=procedure;wc.hInstance=instance;wc.hCursor=LoadCursorA(nullptr,(const char*)32512);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);wc.lpszClassName="CyberGuardWindow";if(!RegisterClassA(&wc))return 1;
    // Create the main window and keep it running by processing Windows messages.
    HWND w=CreateWindowExA(0,wc.lpszClassName,"CyberGuard - Password Security Analyzer",WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,696,530,nullptr,nullptr,instance,nullptr);if(!w)return 2;ShowWindow(w,SW_SHOW);UpdateWindow(w);MSG msg{};int status;while((status=GetMessageA(&msg,nullptr,0,0))>0){if(!IsDialogMessageA(w,&msg)){TranslateMessage(&msg);DispatchMessageA(&msg);}}return status<0?3:0;}
}
// Use the appropriate starting function for the Linux cross-build or Visual Studio build.
#ifdef CYBERGUARD_CROSS
extern "C" void mainCRTStartup(){ExitProcess(run());}
#else
int WINAPI WinMain(HINSTANCE,HINSTANCE,char*,int){return run();}
#endif
