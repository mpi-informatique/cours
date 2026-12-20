#include <limits.h>

static int max(int a, int b) { return a > b ? a : b; }
static int min(int a, int b) { return a < b ? a : b; }

double findMedianSortedArrays(int *nums1, int nums1Size, int *nums2, int nums2Size) {
    if (nums1Size > nums2Size) return findMedianSortedArrays(nums2, nums2Size, nums1, nums1Size);
    int n = nums1Size, m = nums2Size;
    int g = 0, d = n; // dichotomie sur le nombre i d'éléments pris dans nums1
    while (g <= d) {
        int i = (g + d) / 2;
        int j = (n + m + 1) / 2 - i; // nombre d'éléments pris dans nums2
        int g1 = i > 0 ? nums1[i - 1] : INT_MIN;
        int d1 = i < n ? nums1[i] : INT_MAX;
        int g2 = j > 0 ? nums2[j - 1] : INT_MIN;
        int d2 = j < m ? nums2[j] : INT_MAX;
        if (g1 <= d2 && g2 <= d1) {
            if ((n + m) % 2 == 1) return max(g1, g2);
            return (max(g1, g2) + min(d1, d2)) / 2.0;
        }
        if (g1 > d2) d = i - 1;
        else g = i + 1;
    }
    return 0.0;
}
