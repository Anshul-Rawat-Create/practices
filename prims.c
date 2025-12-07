#include <stdio.h>
#include <stdlib.h>

int abs(int x) { return x < 0 ? -x : x; }

int manhattan(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

int minCostConnectPoints(int points[][2], int n) {
    
    int inMST[n];
    int minDist[n];

    for (int i = 0; i < n; i++) {
        inMST[i] = 0;
        minDist[i] = 1e9;  // large number
    }

    // Start from point 0
    minDist[0] = 0;
    int total = 0;

    for (int i = 0; i < n; i++) {
        int u = -1;

        // Pick the unvisited node with minimum minDist
        for (int j = 0; j < n; j++) {
            if (!inMST[j] && (u == -1 || minDist[j] < minDist[u])) {
                u = j;
            }
        }

        inMST[u] = 1;
        total += minDist[u];

        // Update distances to all other unvisited nodes
        for (int v = 0; v < n; v++) {
            if (!inMST[v]) {
                int d = manhattan(
                    points[u][0], points[u][1],
                    points[v][0], points[v][1]
                );

                if (d < minDist[v])
                    minDist[v] = d;
            }
        }
    }

    return total;
}

int main() {
    int points[][2] = {
        {0,0},
        {2,2},
        {3,10},
        {5,2},
        {7,0}
    };

    int n = 5;

    int ans = minCostConnectPoints(points, n);
    printf("Minimum Cost = %d\n", ans);

    return 0;
}