#include<bits/stdc++.h>
using namespace std;
struct tab
{
        int b, c;
};
class lcs
{
        private:
        tab** dp1;
        int m, n;
        tab** dp2;
        string x, y;
        public:
        lcs()
        {
                cout<<"Enter X: "; cin>>x;
                cout<<"Enter Y: "; cin>>y;
                m=x.length(); n=y.length();
                dp1=new tab*[m+1];
                dp2=new tab*[m+1];
                for(int i=0; i<=m; i++)
                {
                        dp1[i]=new tab[n+1];
                        dp2[i]=new tab[n+1];
                }
                for(int i=0; i<=m; i++)
                {
                        for(int j=0; j<=n; j++)
                        {
                                dp2[i][j].c=-1;
                        }
                }
        }
        void lcs_bu()
        {
                for(int i=0; i<=m; i++)
                {
                        dp1[i][0].c=0;
                }
                for(int i=1; i<=n; i++)
                {
                        dp1[0][i].c=0;
                }
                for(int i=1; i<=m; i++)
                {
                        for(int j=1; j<=n; j++)
                        {
                                if(x[i-1]==y[j-1])
                                {
                                        dp1[i][j].c=dp1[i-1][j-1].c+1;
                                        dp1[i][j].b=0;
                                }
                                else if(dp1[i-1][j].c>=dp1[i][j-1].c)
                                {
                                        dp1[i][j].c=dp1[i-1][j].c;
                                        dp1[i][j].b=1;
                                }
                                else
                                {
                                        dp1[i][j].c=dp1[i][j-1].c;
                                        dp1[i][j].b=2;
                                }
                        }
                }
        }
        int lcs_td(int i, int j)
        {
                if(dp2[i][j].c!=-1) return dp2[i][j].c;
                if(i==0||j==0)
                {
                        dp2[i][j].c=0; return 0;
                }
                if(x[i-1]==y[j-1])
                {
                        dp2[i][j].c=lcs_td(i-1, j-1)+1;
                        dp2[i][j].b=0;
                        return dp2[i][j].c;
                }
                int l1=lcs_td(i-1, j);
                int l2=lcs_td(i, j-1);
                if(l1>=l2)
                {
                        dp2[i][j].c=l1;
                        dp2[i][j].b=1;
                        return dp2[i][j].c;
                }
                dp2[i][j].c=l2;
                dp2[i][j].b=2;
                return l2;
        }
        string lcs_dc(int i, int j)
        {
                if(i==0||j==0) return "";
                if(x[i-1]==y[j-1])
                {
                        return lcs_dc(i-1, j-1)+x[i-1];
                }
                string l1=lcs_dc(i-1, j);
                string l2=lcs_dc(i, j-1);
                if(l1.length()>=l2.length()) return l1;
                return l2;
        }
        void get_lcs(tab** dp, int i, int j, string& s)
        {
                if(i==0||j==0) return;
                if(dp[i][j].b==0)
                {
                        s=x[i-1]+s;
                        get_lcs(dp, i-1, j-1, s);
                }
                else if(dp[i][j].b==1)
                {
                        get_lcs(dp, i-1, j, s);
                }
                else
                {
                        get_lcs(dp, i, j-1, s);
                }
        }
        void display()
        {
                string bu, td, dc;
                bu=""; td=""; dc="";
                lcs_bu();
                int res1=dp1[m][n].c;
                int res2=lcs_td(m, n);
                dc=lcs_dc(m, n);
                int res3=dc.length();
                get_lcs(dp1, m, n, bu);
                get_lcs(dp2, m, n, td);
                cout<<"Bottom Up:"<<endl;
                cout<<"LCS Length: "<<res1<<endl;
                cout<<"LCS: "<<bu<<endl;
                cout<<"Top Down: "<<endl;
                cout<<"LCS Length: "<<res2<<endl;
                cout<<"LCS: "<<td<<endl;
                cout<<"Divide & Conquer: "<<endl;
                cout<<"LCS Length: "<<res3<<endl;
                cout<<"LCS: "<<dc<<endl;
        }
};
int main()
{
        lcs l;
        l.display();
}