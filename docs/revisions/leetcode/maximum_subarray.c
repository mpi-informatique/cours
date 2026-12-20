int maxSubArray(int *nums, int numsSize) {
    // courant : somme maximale d'un sous-tableau se terminant à l'indice i
    int max = nums[0];
    int courant = nums[0];
    for (int i = 1; i < numsSize; i++) {
        if (courant < 0) courant = nums[i];
        else courant += nums[i];
        if (courant > max) max = courant;
    }
    return max;
}
