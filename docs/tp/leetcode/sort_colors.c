void sortColors(int *nums, int numsSize) {
    // Drapeau hollandais : [0..i-1] vaut 0, [i..j-1] vaut 1, [r+1..n-1] vaut 2
    int i = 0, j = 0, r = numsSize - 1;
    while (j <= r) {
        if (nums[j] == 0) {
            int tmp = nums[i]; nums[i++] = nums[j]; nums[j++] = tmp;
        } else if (nums[j] == 2) {
            int tmp = nums[j]; nums[j] = nums[r]; nums[r--] = tmp;
        } else j++;
    }
}
