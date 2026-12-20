static int max(int a, int b) {
    return a > b ? a : b;
}

int maxProfit(int *prices, int pricesSize) {
    // Automate à 3 états : repos (peut acheter), detenu (possède l'action), vendu (délai)
    int repos = 0;
    int detenu = -prices[0];
    int vendu = 0;
    for (int i = 1; i < pricesSize; i++) {
        int prec_vendu = vendu;
        vendu = detenu + prices[i];
        detenu = max(detenu, repos - prices[i]);
        repos = max(repos, prec_vendu);
    }
    return max(repos, vendu);
}
