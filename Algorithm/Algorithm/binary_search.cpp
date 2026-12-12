#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
#include<functional>
using namespace std;

// 在数据存在二段性下使用
// 注意mid 循环条件等细节问题

//
//class Solution {
//public:
//    int search(vector<int>& nums, int target) {
//        int left = 0, right = nums.size() - 1;
//        while (left <= right)
//        {
//            int mid = left + (right - left + 1) / 2; // 防溢出写法
//            if (nums[mid] < target)
//                left = mid + 1;
//            else if (nums[mid] > target)
//                right = mid - 1;
//            else
//                return mid;
//        }
//        return -1;
//    }
//};


// https://leetcode.cn/problems/find-first-and-last-position-of-element-in-sorted-array/
//class Solution {
//public:
//    vector<int> searchRange(vector<int>& nums, int target) {
//        if (!nums.size())
//            return { -1,-1 };
//
//        int left = 0, right = nums.size() - 1, lindex = 0, rindex = 0;
//        // 二分左端点
//        while (left < right)
//        {
//            int mid = left + (right - left) / 2;
//            if (nums[mid] >= target)
//            {
//                right = mid;
//            }
//            else
//            {
//                left = mid + 1;
//            }
//        }
//        if (nums[left] != target)
//            return{ -1,-1 };
//        lindex = left;
//        // 二分右端点
//        left = 0;
//        right = nums.size() - 1;
//        while (left < right)
//        {
//            int mid = left + (right - left + 1) / 2;
//            if (nums[mid] <= target)
//            {
//                left = mid;
//            }
//            else
//            {
//                right = mid - 1;
//            }
//        }
//        rindex = right;
//
//        return { lindex,rindex };
//    }
//};


// https://leetcode.cn/problems/sqrtx/description/
//class Solution {
//public:
//    int mySqrt(int x) {
//        if (x < 1)
//            return 0;
//        int left = 1, right = x;
//        while (left < right)
//        {
//            long long mid = left + (right - left + 1) / 2;
//            if (mid * mid <= x)
//                left = mid;
//            else
//                right = mid - 1;
//        }
//
//        return left;
//    }
//};


// https://leetcode.cn/problems/search-insert-position/description/
//class Solution {
//public:
//    int searchInsert(vector<int>& nums, int target) {
//        int left = 0, right = nums.size() - 1;
//        while (left < right)
//        {
//            int mid = left + (right - left + 1) / 2;
//            if (nums[mid] <= target)
//                left = mid;
//            else
//                right = mid - 1;
//        }
//        if (nums[left] < target)
//            return left + 1;
//        return left;
//    }
//};


// https://leetcode.cn/problems/peak-index-in-a-mountain-array/description/
//class Solution {
//public:
//    int peakIndexInMountainArray(vector<int>& arr) {
//        int left = 1, right = arr.size() - 2;
//        while (left < right)
//        {
//            int mid = left + (right - left + 1) / 2;
//            if (arr[mid] > arr[mid - 1])
//                left = mid;
//            else
//                right = mid - 1;
//        }
//        return left;
//    }
//};


// https://leetcode.cn/problems/find-peak-element/submissions/701480732/
//class Solution {
//public:
//    int findPeakElement(vector<int>& nums) {
//        int left = 0, right = nums.size() - 1;
//        while (left < right)
//        {
//            int mid = left + (right - left) / 2;
//            if (nums[mid] > nums[mid + 1])
//            {
//                right = mid;
//            }
//            else
//            {
//                left = mid + 1;
//            }
//        }
//        return left;
//    }
//};


// https://leetcode.cn/problems/find-minimum-in-rotated-sorted-array/submissions/701806092/
//class Solution {
//public:
//    int findMin(vector<int>& nums) {
//        int size = nums.size();
//        int left = 0, right = size - 1;
//        while (left < right)
//        {
//            int mid = left + (right - left) / 2;
//            if (nums[mid] > nums[size - 1])
//            {
//                left = mid + 1;
//            }
//            else
//            {
//                right = mid;
//            }
//        }
//        return nums[left];
//    }
//};


// https://leetcode.cn/problems/que-shi-de-shu-zi-lcof/description/
// 
// 解法一：hash
// 解法二：历遍
// 解法三：数学（高斯求和）
// 解法四：^按位异或
// 解法五：二分查找
// 
//class Solution {
//public:
//    int takeAttendance(vector<int>& records) {
//        int left = 0, right = records.size() - 1;
//        while (left < right)
//        {
//            int mid = left + (right - left) / 2;
//            if (records[mid] == mid)
//            {
//                left = mid + 1;
//            }
//            else
//            {
//                right = mid;
//            }
//        }
//        if (records[left] == left)
//        {
//            return left + 1;
//        }
//        return left;
//    }
// 
// 
//};


// https://ac.nowcoder.com/acm/problem/229023
//#include<iostream>
//#include<algorithm>
//#include<unordered_map>
//using namespace std;
//
//int n, m;
//unordered_map<int, int> cnt; // 记录每种声部的人数
//
//bool check(int x) // 判断最多⼈数为 x 时，能否分成 m 组
//{
//	int groups = 0;
//	for (auto& [a, b] : cnt)
//	{
//		groups += b / x + (b % x == 0 ? 0 : 1);
//	}
//	return groups <= m;
//}
//
//int main()
//{
//	cin >> n >> m;
//	int hmax = 0; //声部的最大人数
//	for (int i = 0; i < n; i++)
//	{
//		int tmp = 0;
//		cin >> tmp;
//		hmax = max(hmax,++cnt[tmp]);
//	}
//
//	if (cnt.size() > m)
//	{
//		cout << -1 << endl;
//	}
//	else
//	{
//		// 二分法
//		int left = 1, right = hmax;
//		while (left < right)
//		{
//			int mid = left + (right - left) / 2;
//			if (check(mid))
//				right = mid;
//			else
//				left = mid + 1;
//		}
//		cout << left << endl;
//	}
//
//	return 0;
//}


// https://leetcode.cn/problems/search-in-rotated-sorted-array/description/
//class Solution {
//public:
//    int search(vector<int>& nums, int target) {
//        int n = nums.size();
//        int left = 0, right = n - 1;
//        while (left <= right)
//        {
//            int mid = (right - left + 1) / 2 + left;
//            if (nums[mid] == target)
//                return mid;
//            if (nums[0] <= nums[mid])
//            {
//                if (nums[0] <= target && target < nums[mid]) {
//                    right = mid - 1;
//                }
//                else {
//                    left = mid + 1;
//                }
//            }
//            else
//            {
//                if (nums[mid] < target && target <= nums[n - 1]) {
//                    left = mid + 1;
//                }
//                else {
//                    right = mid - 1;
//                }
//            }
//        }
//
//        return -1;
//    }
//
//};


// https://leetcode.cn/problems/median-of-two-sorted-arrays/description/
//class Solution {
//public:
//    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
//        int m = nums1.size(), n = nums2.size();
//        int left = (m + n + 1) / 2, right = (m + n + 2) / 2;
//
//        std::function<int(int, int, int)> findKth = [&](int i, int j, int k)->int
//            {
//                if (i >= nums1.size())
//                    return nums2[j + k - 1]; // nums1为空数组
//                if (j >= nums2.size())
//                    return nums1[i + k - 1];
//                if (k == 1)
//                    return min(nums1[i], nums2[j]);
//
//                int midVal1 = (i + k / 2 - 1 < nums1.size()) ? nums1[i + k / 2 - 1] : INT_MAX;
//                int midVal2 = (j + k / 2 - 1 < nums2.size()) ? nums2[j + k / 2 - 1] : INT_MAX;
//                if (midVal1 < midVal2)
//                    return findKth(i + k / 2, j, k - k / 2);
//                else
//                    return findKth(i, j + k / 2, k - k / 2);
//
//            };
//
//
//        return (findKth(0, 0, left) + findKth(0, 0, right)) / 2.0;
//    }
//};
