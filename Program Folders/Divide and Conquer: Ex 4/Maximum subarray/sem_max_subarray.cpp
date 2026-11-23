#include<bits/stdc++.h>
using namespace std;
struct coll
{
        int si, ei, sum;
};
class Stocks
{
        private:
        int* arr;
        int n; int N;
        int* vals;
        public:
        Stocks()
        {
                cout<<"Enter the no. of days for which the data is available: "; cin>>N;
                vals=new int[N];
                for(int i=0; i<N; i++)
                {
                        cout<<"Enter A["<<i+1<<"]: "; cin>>vals[i];
                }
                n=N-1;
                arr=new int[n];
                for(int i=0; i<n; i++)
                {
                        arr[i]=vals[i+1]-vals[i];
                        cout<<"Interval["<<i+1<<", "<<i+2<<"]: "<<arr[i]<<endl;
                }
        }
        coll find_max_subarray(int low, int high)
        {
                if(low==high)
                {
                        coll sol;
                        sol.si=sol.ei=low;
                        sol.sum=arr[low];
                        return sol;
                }
                int mid=(low+high)/2;
                coll l=find_max_subarray(low, mid);
                coll r=find_max_subarray(mid+1, high);
                coll c=find_cross_max_subarray(low, mid, high);
                if(l.sum>r.sum)
                {
                        if(l.sum>c.sum) return l;
                        return c;
                }
                if(r.sum>c.sum) return r;
                return c;
        }
        coll find_cross_max_subarray(int low, int mid, int high)
        {
                int ls=INT_MIN;
                int l_max;
                int sum=0;
                for(int i=mid; i>=low; i--)
                {
                        sum+=arr[i];
                        if(sum>ls)
                        {
                                ls=sum;
                                l_max=i;
                        }
                }
                int rs=INT_MIN;
                int r_max;
                sum=0;
                for(int i=mid+1; i<=high; i++)
                {
                        sum+=arr[i];
                        if(sum>rs)
                        {
                                rs=sum;
                                r_max=i;
                        }
                }
                coll sol;
                sol.si=l_max; sol.ei=r_max;
                sol.sum=ls+rs;
                return sol;
        }
        coll find_max_subarray_brute_force()
        {
                int l, r;
                int sum=0;
                int max=INT_MIN;
                for(int i=0; i<n; i++)
                {
                        sum=0;
                        for(int j=i; j<n; j++)
                        {
                                sum+=arr[j];
                                if(sum>max)
                                {
                                        max=sum; l=i; r=j;
                                }
                        }
                }
                coll s;
                s.sum=max;
                s.si=l; s.ei=r;
                return s;
        }
        void display()
        {
                coll c=find_max_subarray(0, n-1);
                cout<<"Start Index: "<<c.si+1<<endl;
                cout<<"End Index: "<<c.ei+2<<endl;
                cout<<"Maximum Sum: "<<c.sum<<endl;
                coll s=find_max_subarray_brute_force();
                cout<<"Start Index(Brute Force): "<<s.si<<endl;
                cout<<"End Index(Brute Force): "<<s.ei<<endl;
                cout<<"Maximum Sum(Brute Force): "<<s.sum<<endl;
        }
};
int main()
{
        Stocks s;
        s.display();
        return 0;
}