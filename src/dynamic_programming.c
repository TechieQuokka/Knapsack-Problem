#include "../include/knapsack.h"

KnapsackSolution* knapsack_solve_dp(const KnapsackInstance* instance) {
    if (!instance || !instance->items || instance->num_items <= 0 || instance->capacity <= 0) {
        return NULL;
    }

    double start_time = knapsack_get_time_ms();

    int n = instance->num_items;
    int W = instance->capacity;

    int** dp = (int**)malloc((n + 1) * sizeof(int*));
    if (!dp) {
        return NULL;
    }

    for (int i = 0; i <= n; i++) {
        dp[i] = (int*)calloc(W + 1, sizeof(int));
        if (!dp[i]) {
            for (int j = 0; j < i; j++) {
                free(dp[j]);
            }
            free(dp);
            return NULL;
        }
    }

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            int item_weight = instance->items[i-1].weight;
            int item_value = instance->items[i-1].value;

            if (item_weight <= w) {
                int include_value = dp[i-1][w - item_weight] + item_value;
                int exclude_value = dp[i-1][w];
                dp[i][w] = (include_value > exclude_value) ? include_value : exclude_value;
            } else {
                dp[i][w] = dp[i-1][w];
            }
        }
    }

    KnapsackSolution* solution = knapsack_solution_create(n);
    if (!solution) {
        for (int i = 0; i <= n; i++) {
            free(dp[i]);
        }
        free(dp);
        return NULL;
    }

    int w = W;
    for (int i = n; i > 0 && w > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            solution->selected[i-1] = true;
            w -= instance->items[i-1].weight;
        }
    }

    knapsack_solution_calculate_totals(solution, instance);

    double end_time = knapsack_get_time_ms();
    solution->solve_time = end_time - start_time;
    solution->is_optimal = true;
    strcpy(solution->algorithm_name, "Dynamic Programming");

    for (int i = 0; i <= n; i++) {
        free(dp[i]);
    }
    free(dp);

    return solution;
}

KnapsackSolution* knapsack_solve_dp_optimized(const KnapsackInstance* instance) {
    if (!instance || !instance->items || instance->num_items <= 0 || instance->capacity <= 0) {
        return NULL;
    }

    double start_time = knapsack_get_time_ms();

    int n = instance->num_items;
    int W = instance->capacity;

    int* prev = (int*)calloc(W + 1, sizeof(int));
    int* curr = (int*)calloc(W + 1, sizeof(int));
    bool** keep = (bool**)malloc(n * sizeof(bool*));

    if (!prev || !curr || !keep) {
        free(prev);
        free(curr);
        free(keep);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        keep[i] = (bool*)calloc(W + 1, sizeof(bool));
        if (!keep[i]) {
            for (int j = 0; j < i; j++) {
                free(keep[j]);
            }
            free(keep);
            free(prev);
            free(curr);
            return NULL;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int w = 0; w <= W; w++) {
            int item_weight = instance->items[i].weight;
            int item_value = instance->items[i].value;

            if (item_weight <= w) {
                int include_value = prev[w - item_weight] + item_value;
                int exclude_value = prev[w];

                if (include_value > exclude_value) {
                    curr[w] = include_value;
                    keep[i][w] = true;
                } else {
                    curr[w] = exclude_value;
                    keep[i][w] = false;
                }
            } else {
                curr[w] = prev[w];
                keep[i][w] = false;
            }
        }

        int* temp = prev;
        prev = curr;
        curr = temp;
    }

    KnapsackSolution* solution = knapsack_solution_create(n);
    if (!solution) {
        for (int i = 0; i < n; i++) {
            free(keep[i]);
        }
        free(keep);
        free(prev);
        free(curr);
        return NULL;
    }

    int w = W;
    for (int i = n - 1; i >= 0; i--) {
        if (keep[i][w]) {
            solution->selected[i] = true;
            w -= instance->items[i].weight;
        }
    }

    knapsack_solution_calculate_totals(solution, instance);

    double end_time = knapsack_get_time_ms();
    solution->solve_time = end_time - start_time;
    solution->is_optimal = true;
    strcpy(solution->algorithm_name, "DP Optimized");

    for (int i = 0; i < n; i++) {
        free(keep[i]);
    }
    free(keep);
    free(prev);
    free(curr);

    return solution;
}