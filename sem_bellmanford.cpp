#include<bits/stdc++.h>
using namespace std;
struct node
{
        int from, to, weight;
        node* next;
};
struct vnode
{
        string name;
        int d, pi;
};
class graf
{
        private:
        node* elist;
        vnode* vertex;
        int n;
        int m;
        public:
        graf()
        {
                cout<<"Enter the no. of vertices: "; cin>>n;
                cout<<"Enter the no. of edges: "; cin>>m;
                vertex=new vnode[n];
                for(int i=0; i<n; i++)
                {
                        cout<<"Enter v["<<i+1<<"] Name: "; cin>>vertex[i].name;
                        vertex[i].d=INT_MAX;
                        vertex[i].pi=-1;
                }
                node* last=NULL;
                elist=NULL;
                for(int i=0; i<m; i++)
                {
                        node* t=new node();
                        cout<<"Enter FROM of Edge["<<i+1<<"]: "; cin>>t->from; t->from--;
                        cout<<"Enter TO of Edge["<<i+1<<"]: "; cin>>t->to; t->to--;
                        cout<<"Enter WEIGHT of Edge["<<i+1<<"]: "; cin>>t->weight;
                        t->next=NULL;
                        if(last==NULL)
                        {
                                elist=t;
                        }
                        else
                        {
                                last->next=t;
                        }
                        last=t;
                }
        }
        void initialise_single_source(int s)
        {
                for(int i=0; i<n; i++)
                {
                        vertex[i].d=INT_MAX;
                        vertex[i].pi=-1;
                }
                vertex[s].d=0;
        }
        void relax(int u, int v, int w)
        {
                if(vertex[u].d!=INT_MAX && vertex[v].d>vertex[u].d+w)
                {
                        vertex[v].d=vertex[u].d+w;
                        vertex[v].pi=u;
                }
        }
        bool bellman_ford(int s)
        {
                initialise_single_source(s);
                node* t;
                for(int i=0; i<n-1; i++)
                {
                        for(t=elist; t!=NULL; t=t->next)
                        {
                                relax(t->from, t->to, t->weight);
                        }
                }
                for(t=elist; t!=NULL; t=t->next)
                {
                        if(vertex[t->from].d!=INT_MAX && vertex[t->to].d>vertex[t->from].d+t->weight) return false;
                }
                return true;
        }
        void display()
        {
                cout<<"Enter Source Vertex Number: "; int s; cin>>s; s--;
                if(!bellman_ford(s))
                {
                        cout<<"As the graph has negative cycles, there is no solution"<<endl;
                        return;
                }
                for(int i=0; i<n; i++)
                {
                        if(i==s)
                        {
                                cout<<"V["<<i+1<<"] is the source vertex"<<endl;
                        }
                        else
                        {
                                cout<<"V["<<i+1<<"].Name: "<<vertex[i].name<<endl;
                                cout<<"V["<<i+1<<"].d: "<<vertex[i].d<<endl;
                                cout<<"V["<<i+1<<"].pi: "<<vertex[i].pi+1<<endl;
                        }
                }
        }
};
int main()
{
        graf g;
        g.display();
}