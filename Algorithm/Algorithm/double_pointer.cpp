#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;


//力扣P202
//class Solution {
//public:
//    int powSum(int n)
//    {
//        int i = 0;
//        int sum = 0;
//        while (n)
//        {
//            i = n % 10;
//            sum += i * i;
//            n /= 10;
//        }
//        return sum;
//    }
//    bool isHappy(int n) {
//        int slow = n;
//        int fast = n;
//        slow = powSum(slow);
//        fast = powSum(fast);
//        fast = powSum(fast);
//class Solution {
//public:
//    int powSum(int n)
//    {
//        int i = 0;
//        int sum = 0;
//        while (n)
//        {
//            i = n % 10;
//            sum += i * i;
//            n /= 10;
//        }
//        return sum;
//    }
//    bool isHappy(int n) {
//        int slow = n;
//        int fast = n;
//        slow = powSum(slow);
//        fast = powSum(fast);
//        fast = powSum(fast);
//        while (slow != fast)
//        {
//            slow = powSum(slow);
//            fast = powSum(fast);
//            fast = powSum(fast);
//        }
//        if (slow == 1)
//            return true;
//        else
//            return false;
//    }
//};
//
//int main()
//{
//    Solution s;
//    int n = 2;
//    cout << s.isHappy(n) << endl;
//
//	return 0;
//}


// 力扣 P11
// 利用向内遍历时存在的单调性，结合双指针
// 
//class Solution {
//public:
//    int maxArea(vector<int>& height) {
//        int left = 0;
//        int right = height.size() - 1;
//        int maxVolume = 0;
//        while (left < right)
//        {
//            int width = right - left;
//            int minHeight = min(height[left], height[right]);
//            int tmp = width * minHeight;
//            maxVolume = max(maxVolume, tmp);
//            if (height[left] > height[right])
//                right--;
//}


// 力扣 P11
// 利用向内遍历时存在的单调性，结合双指针
// 
//class Solution {
//public:
//    int maxArea(vector<int>& height) {
//        int left = 0;
//        int right = height.size() - 1;
//        int maxVolume = 0;
//        while (left < right)
//        {
//            int width = right - left;
//            int minHeight = min(height[left], height[right]);
//            int tmp = width * minHeight;
//            maxVolume = max(maxVolume, tmp);
//            if (height[left] > height[right])
//                right--;
//            else
//                left++;
//        }
//        return maxVolume;
//    }
//};


// 力扣 P611
// 
//class Solution {
//public:
//    int triangleNumber(vector<int>& nums) {
//        int sum = 0;
//		  
//		// 先对vector进行优化，再利用双指针
//        sort(nums.begin(), nums.end());
//        int max = nums.size() - 1;
//        while (max >= 2)
//        {
//            else
//                left++;
//        }
//        return maxVolume;
//    }
//};


// 力扣 P611
// 
//class Solution {
//public:
//    int triangleNumber(vector<int>& nums) {
//        int sum = 0;
//		  
//		// 先对vector进行优化，再利用双指针
//        sort(nums.begin(), nums.end());
//        int max = nums.size() - 1;
//        while (max >= 2)
//        {
//            int left = 0;
//            int right = max - 1;
//            while (left < right)
//            {
//                if (nums[left] + nums[right] > nums[max])
//                {
//                    sum += right - left;
//                    right--;
//                }
//                else
//                    left++;
//
//            }
//            max--;
//        }
//        return sum;
//    }
//};

// https://leetcode.cn/problems/he-wei-sde-liang-ge-shu-zi-lcof/description/
//            int left = 0;
//            int right = max - 1;
//            while (left < right)
//            {
//                if (nums[left] + nums[right] > nums[max])
//                {
//                    sum += right - left;
//                    right--;
//                }
//                else
//                    left++;
//
//            }
//            max--;
//        }
//        return sum;
//    }
//};

// https://leetcode.cn/problems/he-wei-sde-liang-ge-shu-zi-lcof/description/
//            int left = 0;
//            int right = max - 1;
//            while (left < right)
//            {
//                if (nums[left] + nums[right] > nums[max])
//                {
//                    sum += right - left;
//                    right--;
//                }
//                else
//                    left++;
//
//            }
//            max--;
//        }
//        return sum;
//    }
//};

// https://leetcode.cn/problems/he-wei-sde-liang-ge-shu-zi-lcof/description/
// 利用给定数组的有序且递增性，结合双指针法
//class Solution {
//public:
//    vector<int> twoSum(vector<int>& price, int target) {
//        int left = 0, right = price.size() - 1;
//        while (left < right)
//        {
//            if (price[left] + price[right] < target)
//                left++;
//            else if (price[left] + price[right] > target)
//                right--;
//            else
//                return { price[left],price[right] };
//        }
//        return { 0,0 };
//    }
//};


// https://leetcode.cn/problems/3sum/description/
// 利用给定数组的有序且递增性，结合双指针法
//class Solution {
//public:
//    vector<int> twoSum(vector<int>& price, int target) {
//        int left = 0, right = price.size() - 1;
//        while (left < right)
//        {
//            if (price[left] + price[right] < target)
//                left++;
//            else if (price[left] + price[right] > target)
//                right--;
//            else
//                return { price[left],price[right] };
//        }
//        return { 0,0 };
//    }
//};


// https://leetcode.cn/problems/3sum/description/
// 利用给定数组的有序且递增性，结合双指针法
//class Solution {
//public:
//    vector<int> twoSum(vector<int>& price, int target) {
//        int left = 0, right = price.size() - 1;
//        while (left < right)
//        {
//            if (price[left] + price[right] < target)
//                left++;
//            else if (price[left] + price[right] > target)
//                right--;
//            else
//                return { price[left],price[right] };
//        }
//        return { 0,0 };
//    }
//};


// https://leetcode.cn/problems/3sum/description/
// 利用给定数组的有序且递增性，结合双指针法
//class Solution {
//public:
//    vector<int> twoSum(vector<int>& price, int target) {
//        int left = 0, right = price.size() - 1;
//        while (left < right)
//        {
//            if (price[left] + price[right] < target)
//                left++;
//            else if (price[left] + price[right] > target)
//                right--;
//            else
//                return { price[left],price[right] };
//        }
//        return { 0,0 };
//    }
//};


// https://leetcode.cn/problems/3sum/description/
//同上一题类似的解法，先排序再利用双指针，但本题要注意去重以及避免越界问题
//class Solution {
//public:
//    vector<vector<int>> threeSum(vector<int>& nums) {
//        int i = 0;
//        vector<vector<int>> vv;
//        sort(nums.begin(), nums.end());
//        for (i = 0; i <= nums.size() - 3 && nums[i]<=0; i++)
//        {
//            int left = i + 1, right = nums.size() - 1;
//            while (left < right)
//            {
//                vector<int> v;
//                if (nums[left] + nums[right] == 0 - nums[i])
//                {
//                    v.push_back(nums[i]);
//                    v.push_back(nums[left]);
//                    v.push_back(nums[right]);
//                    vv.push_back(v);
//                    left++;
//                    right--;
//                    while (left < right && nums[left] == nums[left - 1])
//                    {
//                        left++;
//                    }
//                    while (left < right && nums[right] == nums[right + 1])
//                    {
//                        right--;
//                    }
//                }
//                else if (nums[left] + nums[right] < 0 - nums[i])
//                {
//                    left++;
//                    while (left < right && nums[left] == nums[left - 1])
//                    {
//                        left++;
//                    }
//                }
//                else
//                {
//                    right--;
//                    while (left < right && nums[left] == nums[left - 1])
//                    {
//                        left++;
//                    }
//                    while (left < right && nums[right] == nums[right + 1])
//                    {
//                        right--;
//                    }
//                }
//                else if (nums[left] + nums[right] < 0 - nums[i])
//                {
//                    left++;
//                    while (left < right && nums[left] == nums[left - 1])
//                    {
//                        left++;
//                    }
//                }
//                else
//                {
//                    right--;
//                    while (left < right && nums[right] == nums[right + 1])
//                    {
//                        right--;
//                    }
//                }
//            }
//            while (nums[i] == nums[i + 1])
//            {
//                i++;
//                if (i > nums.size() - 3)
//                {
//                    break;
//                }
//            }
//        }
//        return vv;
//    }
//};
//
//                    right--;
//                    while (left < right && nums[right] == nums[right + 1])
//                    {
//                        right--;
//                    }
//                }
//            }
//            while (nums[i] == nums[i + 1])
//            {
//                i++;
//                if (i > nums.size() - 3)
//                {
//                    break;
//                }
//            }
//        }
//        return vv;
//    }
//};
//
//                    right--;
//                    while (left < right && nums[right] == nums[right + 1])
//                    {
//                        right--;
//                    }
//                }
//            }
//            while (nums[i] == nums[i + 1])
//            {
//                i++;
//                if (i > nums.size() - 3)
//                {
//                    break;
//                }
//            }
//        }
//        return vv;
//    }
//};
//
//                    right--;
//                    while (left < right && nums[right] == nums[right + 1])
//                    {
//                        right--;
//                    }
//                }
//            }
//            while (nums[i] == nums[i + 1])
//            {
//                i++;
//                if (i > nums.size() - 3)
//                {
//                    break;
//                }
//            }
//        }
//        return vv;
//    }
//};
//
//int main()
//{
//    vector<int> nums = { 0,0,0 };
//    Solution s;
//    vector<vector<int>>ret = s.threeSum(nums);
//    return 0;
//}


// https://leetcode.cn/problems/4sum/description/
//class Solution {
//public:
//    vector<vector<int>> fourSum(vector<int>& nums, int target) {
//        int i = 0;
//        vector<vector<int>> vv;
//        size_t n = nums.size();
//        sort(nums.begin(), nums.end());
//        if (n < 4)
//        {
//            return vv;
//int main()
//{
//    vector<int> nums = { 0,0,0 };
//    Solution s;
//    vector<vector<int>>ret = s.threeSum(nums);
//    return 0;
//}


// https://leetcode.cn/problems/4sum/description/
//class Solution {
//public:
//    vector<vector<int>> fourSum(vector<int>& nums, int target) {
//        int i = 0;
//        vector<vector<int>> vv;
//        size_t n = nums.size();
//        sort(nums.begin(), nums.end());
//        if (n < 4)
//        {
//            return vv;
//int main()
//{
//    vector<int> nums = { 0,0,0 };
//    Solution s;
//    vector<vector<int>>ret = s.threeSum(nums);
//    return 0;
//}


// https://leetcode.cn/problems/4sum/description/
//class Solution {
//public:
//    vector<vector<int>> fourSum(vector<int>& nums, int target) {
//        int i = 0;
//        vector<vector<int>> vv;
//        size_t n = nums.size();
//        sort(nums.begin(), nums.end());
//        if (n < 4)
//        {
//            return vv;
//        }
//        else
//        {
//            for (i = 0; i < n - 3; i++)
//            {
//                int j = i + 1;
//                for (j = i + 1; j < n - 2; j++)
//                {
//                    int left = j + 1, right = n - 1;
//                    long long target1 = (long long)target - (long long)nums[i] - (long long)nums[j];
//                    while (left < right)
//                    {
//                        vector<int> v;
//                        long long sum = nums[left] + nums[right];
//                        if (sum == target1)
//                        {
//                            v = { nums[i],nums[j],nums[left],nums[right] };
//                            vv.push_back(v);
//                            left++;
//                            right--;
//        }
//        else
//        {
//            for (i = 0; i < n - 3; i++)
//            {
//                int j = i + 1;
//                for (j = i + 1; j < n - 2; j++)
//                {
//                    int left = j + 1, right = n - 1;
//                    long long target1 = (long long)target - (long long)nums[i] - (long long)nums[j];
//                    while (left < right)
//                    {
//                        vector<int> v;
//                        long long sum = nums[left] + nums[right];
//                        if (sum == target1)
//                        {
//                            v = { nums[i],nums[j],nums[left],nums[right] };
//                            vv.push_back(v);
//                            left++;
//                            right--;
//        }
//        else
//        {
//            for (i = 0; i < n - 3; i++)
//            {
//                int j = i + 1;
//                for (j = i + 1; j < n - 2; j++)
//                {
//                    int left = j + 1, right = n - 1;
//                    long long target1 = (long long)target - (long long)nums[i] - (long long)nums[j];
//                    while (left < right)
//                    {
//                        vector<int> v;
//                        long long sum = nums[left] + nums[right];
//                        if (sum == target1)
//                        {
//                            v = { nums[i],nums[j],nums[left],nums[right] };
//                            vv.push_back(v);
//                            left++;
//                            right--;
//                            while (left < right && nums[left] == nums[left - 1])
//                            {
//                                left++;
//                            }
//                            while (left < right && nums[right] == nums[right + 1])
//                            {
//                                right--;
//                            }
//                        }
//                        else if (sum < target1)
//                        {
//                            left++;
//                            while (left < right && nums[left] == nums[left - 1])
//                            {
//                                left++;
//                            }
//                        }
//                        else
//                        {
//                            right--;
//                            while (left < right && nums[right] == nums[right + 1])
//                            {
//                                right--;
//                            }
//                        }
//                    }
//                    while (nums[j] == nums[j + 1])
//                    {
//                        j++;
//                        if (j > n - 3)
//                            break;
//                    }
//                }
//                while (nums[i] == nums[i + 1])
//                {
//                    i++;
//                    if (i > n - 4)
//                        break;
//                }
//            }
//        }
//        return vv;
//    }
//};


// https://leetcode.cn/problems/minimum-window-substring/
//class Solution {
//public:
//    string minWindow(string s, string t) {
//        size_t hash1[128] = { 0 };
//        size_t hash2[128] = { 0 };
//        int minlen = INT_MAX;
//        int begin = -1;
//        int kind = 0;
//        for (auto e : t)
//        {
//            if (hash1[e]++ == 0)
//                kind++;
//        }
//        for (int left = 0, right = 0, count = 0; right < s.size(); right++)
//        {
//            char in = s[right];
//            hash2[in]++;
//            if (hash2[in] == hash1[in])
//            {
//                count++;
//            }
//            while (count == kind)
//            {
//                if (right - left + 1 < minlen)
//                {
//                    minlen = right - left + 1;
//                    begin = left;
//                }
//                char out = s[left];
//                if (hash2[out]-- == hash1[out])
//                {
//                    count--;
//                }
//                left++;
//            }
//        }
//        if (begin == -1)
//            return "";
//        else
//        {
//            string ret = s.substr(begin, minlen);
//            return ret;
//        }
//    }
//};


// https://leetcode.cn/problems/trapping-rain-water/description/
//class Solution {
//public:
//    int trap(vector<int>& height) {
//        int n = height.size();
//        vector<int> leftMax(n), rightMax(n);
//        leftMax[0] = height[0];
//        rightMax[n - 1] = height[n - 1];
//        for (int i = 1;i < n;i++)
//        {
//            leftMax[i] = max(leftMax[i - 1], height[i]);
//        }
//        for (int i = n - 2;i >= 0;i--)
//        {
//            rightMax[i] = max(rightMax[i + 1], height[i]);
//        }
//
//        int ret = 0;
//        for (int i = 0;i < n;i++)
//        {
//            ret += min(leftMax[i], rightMax[i]) - height[i];
//        }
//        return ret;
//    }
//};