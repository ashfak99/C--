#include<iostream>
#include<vector>
#include<climits>
using namespace std;

#define VI vector<int>

class Searching{
  public:
    void linearSearchIterative(VI& nums, int target)
    {
        int n=nums.size();
        for(int i=0; i<n; i++)
            if(nums[i]==target)
            {
                cout<<"\nIterative Linear 😁😁Target found at index "<<i<<" that is "<<nums[i];
                return;
            }
        
        cout<<"\nIterative Linear Target not found😢😢";
    }

    void linearSearchRecursive(VI& nums, int target, int idx)
    {
        int n=nums.size();
        if(idx<n)
        {
            if(nums[idx]==target)
            {
                cout<<"\nRecursive Linear 😁😁Target found at index "<<idx<<" that is "<<nums[idx];
                return;
            }
            linearSearchRecursive(nums,target,idx+1);
        }
        else
            cout<<"\nRecursive Linear Target not found😢😢";
    }

    void binarySearchIterative(VI& nums, int target)
    {
        int low=0, high=nums.size()-1, mid=0;
        while (low<=high)
        {
            mid=(low+high)/2;
            if(nums[mid]==target)
            {
                cout<<"\nIterative Binary 😁😁Target found at index "<<mid<<" that is "<<nums[mid];
                return;
            }
            else if(nums[mid]<target)
                low=mid+1;
            else 
                high=mid-1;
        }
        cout<<"\nIterative Binary Target not found😢😢";
    }

    void binarySearchRecursive(VI& nums, int target, int low, int high)
    {
        if(low>high)
        {
            cout<<"\nRecursive Binary Target not found😢😢";
            return;
        }

        int mid=(low+high)/2;

        if(nums[mid]==target)
        {
            cout<<"\nRecursive Binary 😁😁Target found at index "<<mid<<" that is "<<nums[mid];
                return;
        }
        else if(nums[mid]<target)
            binarySearchRecursive(nums,target,mid+1,high);
        else if(nums[mid]>target)
            binarySearchRecursive(nums,target,low,mid-1);
    }
};

class Sorting
{
    int partition(VI& arr, int low, int high)
    {
        int pivot=arr[low], i=low, j=high;
        while (i<j)
        {
            while( i<=high && arr[i]<=pivot)
                i++;
            while (j>=low && arr[j]>pivot)
                j--;
            if(i<j)
                swap(arr[i],arr[j]);
        }
        swap(arr[low],arr[j]);
        return j;
    }
    void quick(VI& target, int low, int high)
    {
        if(low<high)
        {
            int partIndex=partition(target,low,high);
            quick(target,low,partIndex-1);
            quick(target,partIndex+1,high);
        }
    }

    void merge(VI& arr, int low, int mid, int high)
    {
        VI temp;
        int left=low, right=mid+1;
        while(left<=mid && right<=high)
        {
            if(arr[left]<=arr[right])
            {
                temp.emplace_back(arr[left]);
                left++;
            }
            else{
                temp.emplace_back(arr[right]);
                right++;
            }
        }

        while(left<=mid)
        {
            temp.emplace_back(arr[left]);
            left++;
        }
        while (right<=high)
        {
            temp.emplace_back(arr[right]);
            right++;
        }
        for(int i=low; i<=high; i++)
            arr[i]=temp[i-low];
    }

    void mergeSt(VI& arr, int low, int high)
    {
        if(low>=high)   return;
        int mid=(low+high)/2;
        mergeSt(arr,low,mid);
        mergeSt(arr,mid+1,high);
        merge(arr,low,mid,high);
    }

    void countingSortRadix(VI& arr, int exp)
    {
        int n=arr.size();

        VI count(10,0);

        for(int i=0; i<n; i++)
        {
            int digit=(arr[i]/exp)%10;
            count[digit]++;
        }

        for(int i=1; i<10; i++)
            count[i]+=count[i-1];
        
        VI result(n);
        for(int i=n-1; i>=0; i--)
        {
            int digit=(arr[i]/exp)%10;
            result[count[digit]-1]=arr[i];
            count[digit]--;
        }

        for(int i=0; i<n; i++)
            arr[i]=result[i];
    }

    int findMaxElement(VI& nums)
    {
        int x=INT_MIN;
        for(int &n : nums)
            if(n>x)
                x=n;
        return x;
    }

  public:
    VI bubbleSort(VI& target)
    {
        VI nums=target;
        int n=nums.size();
        for(int i=0; i<n-1; i++)
            for(int j=0; j<n-i-1; j++)
                if(nums[j]>nums[j+1])
                    swap(nums[j],nums[j+1]);
        
        return nums;
    }

    VI selectionSort(VI& target)
    {
        VI nums = target;
        int n=nums.size();
        for(int i=0; i<n; i++)
        {
            int minIndx=i;
            for(int j=i+1; j<n; j++)
            {
                if(nums[j]<nums[minIndx])
                    minIndx=j;
            }

            swap(nums[i],nums[minIndx]);
        }
        return nums;
    }

    VI insertionSort(VI& target)
    {
        VI nums = target;
        int n=nums.size();
        for(int i=1; i<n; i++)
        {
            int key=nums[i];
            int j=i-1;

            while (j>=0 && nums[j]>key)
            {
                nums[j+1]=nums[j];
                j--;
            }
            nums[j+1]=key;
        }
        return nums;
    }

    VI quickSort(VI& nums)
    {
        VI tar=nums;
        quick(tar,0,tar.size()-1);
        return tar;
    }

    VI mergeSort(VI& nums)
    {
        VI result=nums;
        mergeSt(result,0,result.size()-1);
        return result;
    }

    VI countingSort(VI& nums, int range)
    {
        int n=nums.size();
        VI c(range+1,0);
        VI result;

        for(int i=0; i<n; i++)
            c[nums[i]]++;

        for(int i=0; i<=range; i++)
        {
            while(c[i]>0)
            {
                result.push_back(i);
                c[i]--;
            }
        }
        return result;
    }

    VI countingSort_prefix(VI& nums, int range)
    {
        int n = nums.size()-1;
        VI count(range+1,0);

        for(int i=0; i<=n; i++)
            count[nums[i]]++;
        
        for(int i=1; i<=range; i++)
            count[i]+=count[i-1];
        
        VI result(n+1);
        for(int i=n; i>=0; i--)
        {
            result[count[nums[i]]-1]=nums[i];
            count[nums[i]]--;
        }
        return result;
    }

    VI radixSort(VI& nums)
    {
        VI result=nums;
        int exp = findMaxElement(result);
        for(int i=1; exp/i >0; i*=10)
            countingSortRadix(result,i);
        
        return result;
    }

    void print(string name, VI& nums)
    {
        cout<<"\n\t\t"<<name<<"\n";
        for(int n : nums)
            cout<<n<<" ";
    }
};

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int n;
    cin>>n;

    VI nums(n);
    for(int i=0; i<n; i++)
        cin>>nums[i];
    
    cout<<"\t\t*****Result*****\n";

    Searching s;

    int target;
    cin>>target;

    s.linearSearchIterative(nums,target);
    s.linearSearchRecursive(nums,target,0);
    s.binarySearchIterative(nums,target);
    s.binarySearchRecursive(nums,target,0,n);
    
    cout<<"\n\n\t\t*****SORTING*****";
    VI nums2=nums;
    Sorting st;
    VI bubble_result=st.bubbleSort(nums2);
    st.print("Bubble Sort",bubble_result);

    VI selection_result = st.selectionSort(nums2);
    st.print("Selection Sort",selection_result);

    VI insertion_result = st.insertionSort(nums2);
    st.print("Insertion sort",insertion_result);

    VI quick_sort = st.quickSort(nums2);
    st.print("Quick Sort", quick_sort);

    VI merge_sort = st.mergeSort(nums2);
    st.print("Merge Sort",merge_sort);

    VI count_sort = st.countingSort(nums2,5);
    st.print("Counting Sort",count_sort);

    VI count_sort_prefix = st.countingSort_prefix(nums2,5);
    st.print("Counting sort prefix", count_sort_prefix);

    VI radix_sort = st.radixSort(nums2);
    st.print("Radix Sort",radix_sort);
    return 0;
}