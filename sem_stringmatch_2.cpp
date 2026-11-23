#include<bits/stdc++.h>
using namespace std;
class string_match
{
        char* T; char* P; char* T1; char* P1;
        int m, n;
        public:
        string_match()
        {
                string text, pattern;
                cout<<"Enter Text: "; cin>>text;
                cout<<"Enter Pattern: "; cin>>pattern;
                m=pattern.length();
                n=text.length();
                T=new char[n+1]; P=new char[m+1];
                T1=new char[n+2]; P1=new char[m+2];
                for(int i=0; i<n; i++)
                {
                        T[i]=text[i];
                        T1[i+1]=T[i];
                }
                T[n]='\0'; T1[n+1]='\0';
                for(int i=0; i<m; i++)
                {
                        P[i]=pattern[i];
                        P1[i+1]=P[i];
                }
                P[m]='\0'; P1[m+1]='\0';
        }
        void naive()
        {
                for(int i=0; i<=n-m; i++)
                {
                        int flag=0;
                        for(int j=0; j<m; j++)
                        {
                                if(P[j]!=T[i+j])
                                {
                                        flag=1; break;
                                }
                        }
                        if(flag==0) cout<<"Pattern Occurs with Valid Shift At: "<<i<<endl;
                }
        }
        int charcode(char c)
        {
                switch(c)
                {
                        case 'A': return 1;
                        case 'B': return 2;
                        case 'C': return 3;
                        default: return 0;
                }
        }
        void Rabin_Karp()
        {
                int d=10; int q=4999;
                int h=1;
                int p=0;
                int t[n+1]; t[0]=0;
                for(int i=0; i<m-1; i++) h=(h*d)%q;
                for(int i=0; i<m; i++)
                {
                        p=(d*p+charcode(P[i]))%q;
                        t[0]=(d*t[0]+charcode(T[i]))%q;
                }
                for(int s=0; s<=n-m; s++)
                {
                        if(p==t[s])
                        {
                                int flag=0;
                                for(int i=0; i<m; i++)
                                {
                                        if(P[i]!=T[s+i])
                                        {
                                                flag=1;
                                                cout<<"Spurius Hit At: "<<s<<endl;
                                                break;
                                        }
                                }
                                if(flag==0) cout<<"Pattern Occurs With Valid Shift At: "<<s<<endl;
                        }
                        if(s<n-m)
                        {
                                t[s+1]=((d*(t[s]-h*charcode(T[s])))+charcode(T[s+m]))%q;
                                if(t[s+1]<0) t[s+1]+=q;
                        }
                }
        }
        void compute_prefix(int* pi)
        {
                pi[1]=0;
                int k=0;
                for(int q=2; q<=m; q++)
                {
                        while(k>0 && P1[k+1]!=P1[q]) k=pi[k];
                        if(P1[k+1]==P1[q]) k++;
                        pi[q]=k;
                }
        }
        void kmp()
        {
                int pi[m+1];
                compute_prefix(pi);
                int k=0;
                for(int q=1; q<=n; q++)
                {
                        while(k>0 && P1[k+1]!=T1[q]) k=pi[k];
                        if(P1[k+1]==T1[q]) k++;
                        if(k==m)
                        {
                                cout<<"Pattern Occurs with Valid Shift At: "<<q-m<<endl;
                        }
                }
        }
        void display()
        {
                cout<<"Naive:"<<endl;
                naive();
                cout<<"Rabin-Karp:"<<endl;
                Rabin_Karp();
                cout<<"KMP:"<<endl;
                kmp();
        }
};
int main()
{
        string_match sm;
        sm.display();
        return 0;
}