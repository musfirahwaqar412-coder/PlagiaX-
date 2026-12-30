// PlagiaX - Beginner Plagiarism Detector
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

const int BLUE=9, GREEN=10, CYAN=11, RED=12, PINK=13, YELLOW=14, WHITE=15, NORMAL=7;
const int MAX_WORDS=20000, MAX_FILES=10;
string words1[MAX_WORDS], words2[MAX_WORDS];
string names[MAX_FILES];
double wordScores[MAX_FILES], phraseScores[MAX_FILES];

void setColor(int c) {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),c);
#endif
}
void say(string s,int c) { setColor(c); cout<<s; setColor(NORMAL); }

string cleanWord(string w) {
    string result="";
    for(int i=0;i<w.length();i++)
        if(isalnum((unsigned char)w[i])) result+=tolower((unsigned char)w[i]);
    return result;
}

string cleanPath(string path) {
    while(!path.empty() && (isspace((unsigned char)path[0]) || path[0]=='"' || path[0]=='\''))
        path.erase(0,1);
    while(!path.empty() && (isspace((unsigned char)path[path.length()-1]) || path[path.length()-1]=='"' || path[path.length()-1]=='\''))
        path.erase(path.length()-1,1);
    return path;
}

int readFile(string &name,string words[]) {
    ifstream file(name.c_str());
    if(!file && name.find('.')==string::npos) {
        string withTxt=name+".txt";
        file.open(withTxt.c_str());
        if(file) name=withTxt;
    }
    if(!file) return -1;
    int count=0; string w;
    while(file>>w && count<MAX_WORDS) {
        w=cleanWord(w);
        if(w!="") words[count++]=w;
    }
    file.close();
    return count;
}

int loadFile(string &name,string words[]) {
    int n=readFile(name,words);
    if(n==-1) {
        say("Error: Could not open \""+name+"\".\n",RED);
        say("Tip: Make sure the file is in the same folder as this program, or paste its full path.\n",YELLOW);
    }
    else if(n<3) { say("Error: File must contain at least 3 words.\n",RED); n=-1; }
    return n;
}

int countCommon(string a[],int n,string b[],int m) {
    bool used[MAX_WORDS]={false}; int count=0;
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            if(a[i]==b[j] && !used[j]) { count++; used[j]=true; break; }
    return count;
}

int countPhrases(string a[],int n,string b[],int m,bool show) {
    int count=0;
    for(int i=0;i<n-2;i++)
        for(int j=0;j<m-2;j++)
            if(a[i]==b[j] && a[i+1]==b[j+1] && a[i+2]==b[j+2]) {
                count++;
                if(show && count<=10)
                    cout<<"  - "<<a[i]<<" "<<a[i+1]<<" "<<a[i+2]<<endl;
                break;
            }
    return count;
}

double percent(int part,int total) {
    if(total<=0) return 0;
    return part*100.0/total;
}
string verdict(double s) {
    if(s>=60) return "HIGH";
    if(s>=25) return "MEDIUM";
    return "LOW";
}
int scoreColor(double s) {
    if(s>=60) return RED;
    if(s>=25) return YELLOW;
    return GREEN;
}

void compareFiles(int n,int m,bool show,double &ws,double &ps) {
    ws=percent(countCommon(words1,n,words2,m),n);
    ps=percent(countPhrases(words1,n,words2,m,show),n-2);
}

void printBar(string label,double score,int color) {
    int filled=(int)(score/5+0.5);
    cout<<"   "<<label<<" [";
    setColor(color);
    for(int i=0;i<20;i++) cout<<(i<filled?'#':'-');
    setColor(NORMAL);
    cout<<"] "<<score<<"%\n";
}
void printResult(string name,double ws,double ps) {
    int c=scoreColor(ps);
    say(name,WHITE); say("  >> "+verdict(ps)+" <<\n",c);
    printBar("Word  ",ws,CYAN); printBar("Phrase",ps,c);
}
string askName(string msg) {
    string name; say(msg,CYAN); getline(cin,name); return cleanPath(name);
}
void saveHistory(string f1,string f2,double ws,double ps) {
    ofstream file("history.txt",ios::app);
    if(file) file<<f1<<" vs "<<f2<<" | Word: "<<ws
                 <<"% | Phrase: "<<ps<<"% | "<<verdict(ps)<<endl;
    else cout<<"Could not save the history.\n";
}

void compareTwo() {
    string f1=askName("File to check: ");
    int n=loadFile(f1,words1); if(n==-1) return;
    string f2=askName("Reference file: ");
    int m=loadFile(f2,words2); if(m==-1) return;
    double ws,ps;
    say("\nMatching phrases (first 10):\n",PINK);
    compareFiles(n,m,true,ws,ps);
    cout<<"\n"; printResult(f2,ws,ps); saveHistory(f1,f2,ws,ps);
}

void sortResults(int count) {
    for(int i=0;i<count-1;i++)
        for(int j=0;j<count-1-i;j++)
            if(phraseScores[j]<phraseScores[j+1] ||
              (phraseScores[j]==phraseScores[j+1] && wordScores[j]<wordScores[j+1])) {
                double t=phraseScores[j]; phraseScores[j]=phraseScores[j+1]; phraseScores[j+1]=t;
                t=wordScores[j]; wordScores[j]=wordScores[j+1]; wordScores[j+1]=t;
                string s=names[j]; names[j]=names[j+1]; names[j+1]=s;
            }
}

void compareMany() {
    string f1=askName("File to check: ");
    int n=loadFile(f1,words1); if(n==-1) return;
    int count=0;
    while(count<MAX_FILES) {
        string name=askName("Reference file (press Enter to finish): ");
        if(name=="") break;
        int m=loadFile(name,words2); if(m==-1) continue;
        names[count]=name;
        compareFiles(n,m,false,wordScores[count],phraseScores[count]);
        saveHistory(f1,name,wordScores[count],phraseScores[count]);
        count++;
    }
    if(count==0) { say("No reference files were checked.\n",RED); return; }
    sortResults(count);
    say("\n===== RANKING (most similar first) =====\n",PINK);
    for(int i=0;i<count;i++) {
        cout<<i+1<<". ";
        printResult(names[i],wordScores[i],phraseScores[i]);
    }
}

void showHistory() {
    ifstream file("history.txt"); string line; bool found=false;
    while(getline(file,line)) { cout<<line<<endl; found=true; }
    file.close();
    if(!found) say("No comparison history found.\n",YELLOW);
}
void clearHistory() {
    string ans=askName("Are you sure you want to clear the history? (y/n): ");
    if(ans=="y" || ans=="Y") {
        ofstream file("history.txt"); file.close();
        say("History cleared successfully.\n",GREEN);
    }
}

int birdColor(char c,int row) {
    if(c=='\\' || c=='/' || c=='_') return row%2==0?CYAN:PINK;
    if(c=='o') return WHITE;
    return YELLOW;
}
void printBird() {
    const string bird[6]={
        " \\\\\\\\                 //// ","  \\\\\\\\\\\\   .---.   //////  ",
        "   \\\\\\\\\\\\ ( o o ) //////   ","     \\\\\\\\\\ ( v ) /////     ",
        "       \\\\\\\\ \\_/ ////       ","            ' '            "
    };
    for(int r=0;r<6;r++) {
        cout<<string((80-27)/2,' ');
        string part=""; int old=-1;
        for(int i=0;i<bird[r].length();i++) {
            int c=birdColor(bird[r][i],r);
            if(c!=old && part!="") { say(part,old); part=""; }
            old=c; part+=bird[r][i];
        }
        say(part,old); cout<<endl;
    }
}

void printLogo() {
    const int colors[5]={CYAN,YELLOW,YELLOW,RED,RED};
    const string logo[5]={
        " ____    _          _       ____   ___      _     __  __",
        "|  _ \\  | |        / \\     / ___| |_ _|    / \\    \\ \\/ /",
        "| |_) | | |       / _ \\   | |  _   | |    / _ \\    \\  / ",
        "|  __/  | |___   / ___ \\  | |_| |  | |   / ___ \\   /  \\ ",
        "|_|     |_____| /_/   \\_\\  \\____| |___| /_/   \\_\\ /_/\\_\\"
    };
    for(int i=0;i<5;i++) {
        cout<<string((80-56)/2,' ');
        say(logo[i]+"\n",colors[i]);
    }
}
void printBar(string text) {
    int width=76, left=(width-text.length())/2;
    string line=string(left,' ')+text;
    line+=string(width-line.length(),' ');
    cout<<"  "; say(line,WHITE+16*BLUE); cout<<endl;
}
void printWelcome() {
    cout<<"\n"; printBird(); cout<<"\n"; printLogo(); cout<<"\n";
    printBar("P L A G I A R I S M    D E T E C T O R");
    cout<<"\n"; say("       .\n\n",GREEN);
}

int main() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    printWelcome();
    string choice;
    do {
        say("  +--------------------------------------------------------------+\n",CYAN);
        say("  |                       MAIN MENU                              |\n",YELLOW);
        say("  +--------------------------------------------------------------+\n",CYAN);
        say("   [1] Compare two text files\n",GREEN);
        say("   [2] Compare one file with multiple files (ranking)\n",CYAN);
        say("   [3] View comparison history\n",YELLOW);
        say("   [4] Clear comparison history\n",BLUE);
        say("   [5] Exit\n",RED);
        say("  --------------------------------------------------------------\n",CYAN);
        say("   Enter your choice: ",WHITE);
        if(!getline(cin,choice)) break;
        choice=cleanPath(choice);
        if(choice=="1") compareTwo();
        else if(choice=="2") compareMany();
        else if(choice=="3") showHistory();
        else if(choice=="4") clearHistory();
        else if(choice!="5") say("Invalid choice. Please enter a number from 1 to 5.\n",RED);
    } while(choice!="5");
    say("\nThank you for using PlagiaX!\n",GREEN);
    return 0;
}

