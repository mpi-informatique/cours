int findKthLargest(int *nums, int numsSize, int k) {
    int cible = numsSize - k; // indice recherché dans le tableau trié
    int g = 0, d = numsSize - 1;
    while (g < d) {
        int pivot = nums[(g + d) / 2];
        // Partition en 3 zones : [g..i-1] < pivot, [i..j-1] == pivot, [r+1..d] > pivot
        int i = g, j = g, r = d;
        while (j <= r) {
            if (nums[j] < pivot) {
                int tmp = nums[i]; nums[i++] = nums[j]; nums[j++] = tmp;
            } else if (nums[j] > pivot) {
                int tmp = nums[j]; nums[j] = nums[r]; nums[r--] = tmp;
            } else j++;
        }
        if (cible < i) d = i - 1;
        else if (cible > r) g = r + 1;
        else return pivot;
    }
    return nums[g];
}
