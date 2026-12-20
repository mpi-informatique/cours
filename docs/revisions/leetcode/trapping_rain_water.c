int trap(int *height, int heightSize) {
    int gauche = 0;
    int droite = heightSize - 1;
    int max_gauche = 0;
    int max_droite = 0;
    int eau = 0;

    while (gauche <= droite) {
        if (height[gauche] <= height[droite]) {
            if (height[gauche] > max_gauche)
                max_gauche = height[gauche];
            eau += max_gauche - height[gauche];
            gauche++;
        } else {
            if (height[droite] > max_droite)
                max_droite = height[droite];
            eau += max_droite - height[droite];
            droite--;
        }
    }

    return eau;
}
