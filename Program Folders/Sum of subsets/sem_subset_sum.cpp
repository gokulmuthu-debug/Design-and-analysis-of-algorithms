#include<bits/stdc++.h>
using namespace std;
class SS
{
        private:
        int* arr; int n;
        bool* x;
        int s, t, r, k;
        public:
        SS()
        {
                cout<<"Enter set size: "; cin>>n;
                arr=new int[n];
                x=new bool[n];
                r=0;
                for(int i=0; i<n; i++)
                {
                        cout<<"Enter A["<<i+1<<"]: "; cin>>arr[i];
                        r+=arr[i];
                }
                cout<<"Enter Target Sum: "; cin>>t;
                s=0; k=0;
        }
        void subset_sum(int sum, int rl, int kd)
        {
                if(sum==t)
                {
                        cout<<"Subset: ";
                        for(int i=0; i<kd; i++)
                        {
                                if(x[i])
                                {
                                        cout<<arr[i]<<" ";
                                }
                        }
                        cout<<endl;
                }
                if(sum+arr[kd]<=t)
                {
                        x[kd]=true;
                        subset_sum(sum+arr[kd], rl-arr[kd], kd+1);
                        if(sum+rl-arr[kd]>=t)
                        {
                                x[kd]=false;
                                subset_sum(sum, rl-arr[kd], kd+1);
                        }
                }
        }
        void display()
        {
                subset_sum(s, r, k);
        }
};
int main()
{
        SS s;
        s.display();
        return 0;
}