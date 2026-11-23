#include<bits/stdc++.h>
using namespace std;
class mcm
{
        private:
        int** m; int n; int** m2;
        int** s; int** s2;
        int* p;
        string order1, order2;
        public:
        mcm()
        {
                cout<<"Enter the size of order: "; cin>>n;
                p=new int[n+1];
                for(int i=0; i<=n; i++)
                {
                        cout<<"Enter p["<<i<<"]: "; cin>>p[i];
                }
                m=new int*[n+1]; m2=new int*[n+1];
                s=new int*[n+1]; s2=new int*[n+1];
                for(int i=0; i<=n; i++)
                {
                        m[i]=new int[n+1]; m2[i]=new int[n+1];
                        s[i]=new int[n+1]; s2[i]=new int[n+1];
                }
                order1=""; order2="";
        }
        void mco()
        {
                for(int i=0; i<n; i++)
                {
                        m[i][i]=0;
                }
                for(int l=1; l<n; l++)
                {
                        for(int i=1; i<=n-l; i++)
                        {
                                int j=i+l;
                                m[i][j]=INT_MAX;
                                for(int k=i; k<j; k++)
                                {
                                        int q=m[i][k]+m[k+1][j]+p[i-1]*p[k]*p[j];
                                        if(q<m[i][j])
                                        {
                                                m[i][j]=q;
                                                s[i][j]=k;
                                        }
                                }
                        }
                }
        }
        int mco_dc(int i, int j)
        {
                if(i>=j)
                {
                        m2[i][j]=0;
                        return 0;
                }
                int min=INT_MAX;
                for(int k=i; k<j; k++)
                {
                        int q=mco_dc(i, k)+mco_dc(k+1, j)+p[i-1]*p[k]*p[j];
                        if(q<min)
                        {
                                min=q;
                                s2[i][j]=k;
                        }
                }
                m2[i][j]=min;
                return min;
        }
        void paren(int** M, int** S, int i, int j, string& order)
        {
                if(i>=j)
                {
                        order+="A"+to_string(i);
                }
                else
                {
                        order+="(";
                        paren(M, S, i, S[i][j], order);
                        paren(M, S, S[i][j]+1, j, order);
                        order+=")";
                }
        }
        void display()
        {
                mco();
                int max=mco_dc(1, n);
                paren(m, s, 1, n, order1);
                paren(m2, s2, 1, n, order2);
                cout<<"No. of multiplications in Top Down MCO: "; cout<<m[1][n]<<endl;
                cout<<"Order of Top Down MCO: "; cout<<order1<<endl;
                cout<<"No. of multiplications in DC MCO: "<<max<<endl;
                cout<<"Order of DC MCO: "<<order2<<endl;
        }
};
int main()
{
        mcm m;
        m.display();
}