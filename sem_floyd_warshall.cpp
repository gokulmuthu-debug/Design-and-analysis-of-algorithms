#include<bits/stdc++.h>
using namespace std;
class graf
{
        private:
        int** w;
        int** d;
        int** pi;
        int n, m;
        public:
        graf()
        {
                cout<<"Enter the no. of vertices of the graph: "; cin>>n;
                w=new int*[n]; d=new int*[n]; pi=new int*[n];
                for(int i=0; i<n; i++)
                {
                        w[i]=new int[n]; d[i]=new int[n]; pi[i]=new int[n];
                }
                cout<<"Enter the no. of edges of the graph: "; cin>>m;
                for(int i=0; i<n; i++)
                {
                        for(int j=0; j<n; j++)
                        {
                                w[i][j]=INT_MAX;
                                if(i==j) w[i][j]=0;
                        }
                }
                for(int i=0; i<m; i++)
                {
                        int u, v, wt;
                        cout<<"Enter FROM of edge["<<i+1<<"]: "; cin>>u; u--;
                        cout<<"Enter TO of edge["<<i+1<<"]: "; cin>>v; v--;
                        cout<<"Enter WEIGHT of edge["<<i+1<<"]: "; cin>>wt;
                        w[u][v]=wt;
                }
        }
        void initialise()
        {
                for(int i=0; i<n; i++)
                {
                        for(int j=0; j<n; j++)
                        {
                                d[i][j]=w[i][j];
                                if(w[i][j]!=INT_MAX && i!=j) pi[i][j]=i;
                                else pi[i][j]=-1;
                        }
                }
        }
        bool floyd_warshall()
        {
                initialise();
                for(int k=0; k<n; k++)
                {
                        for(int i=0; i<n; i++)
                        {
                                for(int j=0; j<n; j++)
                                {
                                        if(d[i][k]!=INT_MAX && d[k][j]!=INT_MAX && d[i][j]>d[i][k]+d[k][j])
                                        {
                                                d[i][j]=d[i][k]+d[k][j];
                                                pi[i][j]=pi[k][j];
                                        }
                                }
                        }
                }
                for(int i=0; i<n; i++)
                {
                        if(d[i][i]<0)
                        {
                                cout<<"Graph contains negative cycles"<<endl; return false;
                        }
                }
                return true;
        }
        void display()
        {
                floyd_warshall();
                cout<<"D:"<<endl;
                for(int i=0; i<n; i++)
                {
                        for(int j=0; j<n; j++) cout<<d[i][j]<<"\t"; cout<<endl;
                }
                cout<<"Pi:"<<endl;
                for(int i=0; i<n; i++)
                {
                        for(int j=0; j<n; j++) cout<<pi[i][j]+1<<"\t"; cout<<endl;
                }
        }
};
int main()
{
        graf g;
        g.display();
}