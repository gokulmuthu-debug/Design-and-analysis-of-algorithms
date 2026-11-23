#include<bits/stdc++.h>
using namespace std;
struct node
{
        float x; node* next;
        node(){x=0.0; next=NULL;}
        node(float a){x=a; next=NULL;}
};
struct head
{
        node* first;
        int count;
        head(){count=0; first=NULL;}
        void insert(node* t)
        {
                if(first==NULL)
                {
                        first=t;
                        count++;
                        return;
                }
                if(t->x < first->x)
                {
                        t->next=first;
                        first=t;
                        count++;
                        return;
                }
                node* temp;
                for(temp=first; temp->next!=NULL && temp->next->x < t->x; temp=temp->next);
                t->next=temp->next;
                temp->next=t;
                count++;
        }
        float del()
        {
                if(first==NULL) return 0.0;
                float x=first->x;
                node* temp=first;
                first=first->next;
                delete temp;
                count--;
                return x;
        }
        bool isEmpty()
        {
                if(count==0) return true; return false;
        }
};
class sorter
{
        private:
        int* a1; int n1; int k1;
        int* a2; int n2; int k2;
        float*  a3; int n3;
        head* bucket;
        public:
        sorter()
        {
                cout<<"Enter the size of A1: "; cin>>n1; a1=new int[n1];
                k1=INT_MIN;
                for(int i=0; i<n1; i++)
                {
                        cout<<"Enter A1["<<i+1<<"]: "; cin>>a1[i];
                        if(a1[i]>k1) k1=a1[i];
                }
                k1++;
                cout<<"Enter the Size of A2: "; cin>>n2; a2=new int[n2];
                k2=INT_MIN;
                for(int i=0; i<n2; i++)
                {
                        cout<<"Enter A2["<<i+1<<"]: "; cin>>a2[i];
                        if(a2[i]>k2) k2=a2[i];
                }
                int d=0;
                while(k2)
                {
                        d++;
                        k2=k2/10;
                }
                k2=d;
                cout<<"Enter the size of A3: "; cin>>n3; a3=new float[n3];
                for(int i=0; i<n3; i++)
                {
                        cout<<"Enter A3["<<i+1<<"]: "; cin>>a3[i];
                }
                bucket=new head[n3];
        }
        void count_sort()
        {
                int b[n1];
                int c[k1]={0};
                for(int i=0; i<n1; i++)
                {
                        c[a1[i]]++;
                }
                for(int i=1; i<k1; i++)
                {
                        c[i]+=c[i-1];
                }
                for(int i=n1-1; i>=0; i--)
                {
                        b[c[a1[i]]-1]=a1[i];
                        c[a1[i]]--;
                }
                for(int i=0; i<n1; i++)
                {
                        a1[i]=b[i];
                }
        }
        void radix_sort()
        {
                int exp=1;
                for(int d=0; d<k2; d++)
                {
                        int* b=new int[n2];
                        int c[10]={0};
                        for(int i=0; i<n2; i++)
                        {
                                c[(a2[i]/exp)%10]++;
                        }
                        for(int i=1; i<10; i++)
                        {
                                c[i]+=c[i-1];
                        }
                        for(int i=n2-1; i>=0; i--)
                        {
                                b[c[(a2[i]/exp)%10]-1]=a2[i];
                                c[(a2[i]/exp)%10]--;
                        }
                        for(int i=0; i<n2; i++)
                        {
                                a2[i]=b[i];
                        }
                        delete[] b;
                        exp*=10;
                }
        }
        void bucket_sort()
        {
                for(int i=0; i<n3; i++)
                {
                        int x=n3*a3[i];
                        if(x>=n3) x=n3-1;
                        node* t=new node(a3[i]);
                        bucket[x].insert(t);
                }
                int k=0;
                for(int i=0; i<n3; i++)
                {
                        while(!(bucket[i].isEmpty()))
                        {
                                a3[k++]=bucket[i].del();
                        }
                }
        }
        void display()
        {
                count_sort();
                radix_sort();
                bucket_sort();
                cout<<"Count Sort Result: ";
                for(int i=0; i<n1; i++) cout<<a1[i]<<" "; cout<<endl;
                cout<<"Radix Sort Result: ";
                for(int i=0; i<n2; i++) cout<<a2[i]<<" "; cout<<endl;
                cout<<"Bucket Sort Result: ";
                for(int i=0; i<n3; i++) cout<<a3[i]<<" "; cout<<endl;
        }
};
int main()
{
        sorter s;
        s.display();
}