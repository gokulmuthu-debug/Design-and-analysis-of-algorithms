#include<bits/stdc++.h>
using namespace std;
class sorter
{
        private:
        int* arr;
        int n;
        int hs;
        public:
        sorter()
        {
                cout<<"Enter Array Size: "; cin>>n;
                hs=n;
                arr=new int[n];
                for(int i=0; i<n; i++)
                {
                        cout<<"Enter A["<<i+1<<"]: "; cin>>arr[i];
                }
        }
        void merge(int low, int mid, int high)
        {
                int n1=mid-low+1;
                int n2=high-mid;
                int l[n1]; int r[n2];
                for(int i=0; i<n1; i++)
                {
                        l[i]=arr[low+i];
                }
                for(int i=0; i<n2; i++)
                {
                        r[i]=arr[mid+i+1];
                }
                int i=0; int j=0; int k=low;
                while(i<n1 && j<n2)
                {
                        if(l[i]<=r[j])
                        {
                                arr[k++]=l[i++];
                        }
                        else
                        {
                                arr[k++]=r[j++];
                        }
                }
                while(i<n1)
                {
                        arr[k++]=l[i++];
                }
                while(j<n2)
                {
                        arr[k++]=r[j++];
                }
        }
        void merge_sort(int low, int high)
        {
                if(low<high)
                {
                        int mid=(low+high)/2;
                        merge_sort(low, mid);
                        merge_sort(mid+1, high);
                        merge(low, mid, high);
                }
        }
        void display()
        {
                rand_quick_sort(0, n-1);
                cout<<endl<<"Sorted Array: ";
                for(int i=0; i<n; i++) cout<<arr[i]<<" ";
                cout<<endl;
        }
        void max_heapify(int i)
        {
                int left=2*i+1;
                int right=2*i+2;
                int largest=i;
                if(left<hs && arr[left]>arr[largest]) largest=left;
                if(right<hs && arr[right]>arr[largest]) largest=right;
                if(largest!=i)
                {
                        int t=arr[i];
                        arr[i]=arr[largest];
                        arr[largest]=t;
                        max_heapify(largest);
                }
        }
        void build_max_heap()
        {
                hs=n;
                for(int i=(n/2)-1; i>=0; i--)
                {
                        max_heapify(i);
                }
        }
        void heap_sort()
        {
                build_max_heap();
                for(int i=n-1; i>=0; i--)
                {
                        int t=arr[i];
                        arr[i]=arr[0];
                        arr[0]=t;
                        hs--;
                        max_heapify(0);
                }
        }
        int partition(int p, int r)
        {
                int x=arr[r];
                int i=p-1;
                for(int j=p; j<r; j++)
                {
                        if(arr[j]<=x)
                        {
                                int t=arr[++i];
                                arr[i]=arr[j];
                                arr[j]=t;
                        }
                }
                int t=arr[++i];
                arr[i]=arr[r];
                arr[r]=t;
                return i;
        }
        void quick_sort(int p, int r)
        {
                if(p<r)
                {
                        int q=partition(p, r);
                        quick_sort(p, q-1);
                        quick_sort(q+1, r);
                }
        }
        int rand_partition(int p, int r)
        {
                int i=p+rand()%(r-p+1);
                int t=arr[i];
                arr[i]=arr[r];
                arr[r]=t;
                return partition(p, r);
        }
        void rand_quick_sort(int p, int r)
        {
                if(p<r)
                {
                        int q=rand_partition(p, r);
                        rand_quick_sort(p, q-1);
                        rand_quick_sort(q+1, r);
                }
        }
};
int main()
{
        sorter s;
        s.display();
        return 0;
}