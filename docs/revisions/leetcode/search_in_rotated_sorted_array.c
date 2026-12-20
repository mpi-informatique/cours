int search(int *nums, int numsSize, int target) {
    int g = 0, d = numsSize - 1; // recherche dans [g..d]
    while (g <= d) {
        int m = (g + d) / 2;
        if (nums[m] == target) return m;
        if (nums[g] <= nums[m]) { // moitié gauche [g..m] triée
            if (nums[g] <= target && target < nums[m]) d = m - 1;
            else g = m + 1;
        } else { // moitié droite [m..d] triée
            if (nums[m] < target && target <= nums[d]) g = m + 1;
            else d = m - 1;
        }
    }
    return -1;
}
