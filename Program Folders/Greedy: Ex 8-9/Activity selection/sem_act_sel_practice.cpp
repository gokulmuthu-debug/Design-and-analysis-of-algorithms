#include<bits/stdc++.h>
using namespace std;
struct act
{
        int ano, s, f;
        act(){ano=0; s=0; f=0;}
        act(int a, int si, int fi){ano=a; s=si; f=fi;}
};
class act_sel
{
        private:
        act* arr;
        int n;
        int s1, s2;
        int* a1; int* a2;
        public:
        act_sel()
        {
                cout<<"Enter the no. of activities: "; cin>>n;
                s1=s2=0;
                arr=new act[n];
                a1=new int[n]; a2=new int[n];
                for(int i=0; i<n; i++)
                {
                        int s, f;
                        cout<<"Enter S["<<i+1<<"]: "; cin>>s;
                        cout<<"Enter F["<<i+1<<"]: "; cin>>f;
                        act a(i, s, f);
                        arr[i]=a;
                }
                for(int i=0; i<n; i++)
                {
                        act key=arr[i];
                        int j;
                        for(j=i-1; j>=0 && arr[j].f > key.f; j--)
                        {
                                arr[j+1]=arr[j];
                        }
                        arr[j+1]=key;
                }
        }
        void greedy_as()
        {
                if(n>0)
                {
                        a1[s1++]=arr[0].ano;
                }
                int k=0;
                for(int i=1; i<n; i++)
                {
                        if(arr[i].s>=arr[k].f)
                        {
                                a1[s1++]=arr[i].ano;
                                k=i;
                        }
                }
        }
        void rec_as(int k)
        {
                int m;
                for(m=k+1; m<=n && arr[m].s < arr[k].f; m++);
                if(m<n)
                {
                        a2[s2++]=arr[m].ano;
                        rec_as(m);
                }
        }
        void display()
        {
                greedy_as();
                if(n>0) a2[s2++]=arr[0].ano;
                rec_as(0);
                cout<<"Greedy: ";
                for(int i=0; i<s1; i++) cout<<a1[i]+1<<" "; cout<<endl;
                cout<<"Recursive: ";
                for(int i=0; i<s2; i++) cout<<a2[i]+1<<" "; cout<<endl;
        }
};
int main()
{
        act_sel a;
        a.display();
}