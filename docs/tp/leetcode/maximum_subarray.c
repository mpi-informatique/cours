int maxSubArray(int *nums, int numsSize) {
    int max = nums[0];
    int cur = nums[0]; // somme maximale d'un sous-tableau se terminant en i
    for (int i = 1; i < numsSize; i++) {
        if (cur < 0) cur = nums[i];
        else cur += nums[i];
        if (cur > max) max = cur;
    }
    return max;
}
