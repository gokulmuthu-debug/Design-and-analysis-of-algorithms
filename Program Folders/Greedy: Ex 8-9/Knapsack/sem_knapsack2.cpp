#include<bits/stdc++.h>
using namespace std;
struct node
{
        int level;
        bool* x;
        float cv, cw, ub;
        node* next;
        node(int l, bool* a, float v, float w,  float u){level=l; x=a; cv=v; cw=w; ub=u; next=NULL;}
        node(int l, bool* a, float v, float w){level=l; x=a; cv=v; cw=w; next=NULL;}
};
struct head
{
        node* first;
        int count;
        head(){first=NULL; count=0;}
        bool isEmpty()
        {
                if(count==0) return true; return false;
        }
        void insert(node* t)
        {
                if(count==0)
                {
                        first=t;
                        count++;
                        return;
                }
                if(t->ub > first->ub)
                {
                        t->next=first;
                        first=t;
                        count++;
                        return;
                }
                node* temp;
                for(temp=first; temp->next!=NULL && temp->next->ub > t->ub; temp=temp->next);
                t->next=temp->next;
                temp->next=t;
                count++;
        }
        node* del()
        {
                if(count==0) return NULL;
                node* t=first;
                first=t->next;
                count--;
                return t;
        }
};
class knapsack
{
        float* v; float* w; int* id;
        int n; float m;
        head* hn;
        public:
        knapsack()
        {
                cout<<"Enter the no. of objects in the knapsack: "; cin>>n;
                cout<<"Enter the max capacity of the knapsack: "; cin>>m;
                v=new float[n]; w=new float[n]; id=new int[n];
                hn=new head();
                for(int i=0; i<n; i++)
                {
                        id[i]=i+1;
                        cout<<"Enter v["<<i+1<<"]: "; cin>>v[i];
                        cout<<"Enter w["<<i+1<<"]: "; cin>>w[i];
                }
        }
        node* ks()
        {
                node* sol=NULL;
                for(int i=0; i<n; i++)
                {
                        int j;
                        float key=v[i]/w[i];
                        float key1=v[i];
                        float key2=w[i];
                        int key3=id[i];
                        for(j=i-1; j>=0 && key < v[j]/w[j]; j--)
                        {
                                v[j+1]=v[j]; w[j+1]=w[j]; id[j+1]=id[j];
                        }
                        v[j+1]=key1; w[j+1]=key2; id[j+1]=key3;
                }
                float max_profit=0.0;
                float vw[n]; bool x[n];
                for(int i=0; i<n; i++)
                {
                        vw[i]=v[i]/w[i];
                        x[i]=false;
                }
                node* t=new node(0, x, 0.0, 0.0, m*vw[0]);
                hn->insert(t);
                while(!(hn->isEmpty()))
                {
                        t=hn->del();
                        if(t->ub > max_profit)
                        {
                                if(t->level==n)
                                {
                                        max_profit=t->cv;
                                        sol=t;
                                }
                                else
                                {
                                        float tw=t->cw+w[t->level];
                                        if(tw<=m)
                                        {
                                                bool* lx=new bool[n];
                                                for(int i=0; i<n; i++) lx[i]=t->x[i];
                                                lx[t->level]=true;
                                                node* lc=new node(t->level+1, lx, t->cv+v[t->level], tw);
                                                if(lc->level<n) lc->ub=lc->cv+(m-tw)*vw[lc->level];
                                                else lc->ub=lc->cv;
                                                hn->insert(lc);
                                        }
                                        bool* rx=new bool[n];
                                        for(int i=0; i<n; i++) rx[i]=t->x[i];
                                        rx[t->level]=false;
                                        node* rc=new node(t->level+1, rx, t->cv, t->cw);
                                        if(rc->level<n) rc->ub=rc->cv+(m-rc->cw)*vw[rc->level];
                                        else rc->ub=rc->cv;
                                        hn->insert(rc);
                                }
                        }
                }
                return sol;
        }
        void display()
        {
                node* t=ks();
                if(t!=NULL)
                {
                        cout<<"Total Profit: "<<t->cv<<endl;
                        cout<<"Total Weight: "<<t->cw<<endl;
                        cout<<"Selected Objects: ";
                        for(int i=0; i<n; i++) if(t->x[i]) cout<<id[i]<<" ";
                        cout<<endl;
                }
        }
};
int main()
{
        knapsack k;
        k.display();
}