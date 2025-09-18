#include "../include/knapsack.h"

int main(void) {
    printf("=== Basic Knapsack Problem Example ===\n\n");

    KnapsackInstance* instance = knapsack_instance_create(5, 15);
    if (!instance) {
        printf("Error: Could not create knapsack instance\n");
        return 1;
    }

    printf("Creating a basic knapsack problem:\n");
    printf("- Knapsack capacity: 15\n");
    printf("- Number of items: 5\n\n");

    knapsack_instance_add_item(instance, 2, 3);   // Item 1: weight=2, value=3
    knapsack_instance_add_item(instance, 3, 4);   // Item 2: weight=3, value=4
    knapsack_instance_add_item(instance, 4, 5);   // Item 3: weight=4, value=5
    knapsack_instance_add_item(instance, 5, 6);   // Item 4: weight=5, value=6
    knapsack_instance_add_item(instance, 9, 7);   // Item 5: weight=9, value=7

    knapsack_print_items_table(instance);

    printf("\nSolving with Dynamic Programming...\n");
    KnapsackSolution* dp_solution = knapsack_solve_dp(instance);
    if (dp_solution) {
        knapsack_solution_print(dp_solution, instance);
    }

    printf("\nSolving with Greedy Algorithm (Ratio)...\n");
    KnapsackSolution* greedy_solution = knapsack_solve_greedy(instance, GREEDY_BY_RATIO);
    if (greedy_solution) {
        knapsack_solution_print(greedy_solution, instance);
    }

    printf("\nComparing solutions:\n");
    if (dp_solution && greedy_solution) {
        int comparison = knapsack_compare_solutions(dp_solution, greedy_solution);
        if (comparison > 0) {
            printf("Dynamic Programming found a better solution.\n");
        } else if (comparison < 0) {
            printf("Greedy Algorithm found a better solution.\n");
        } else {
            printf("Both algorithms found solutions with the same value.\n");
        }
    }

    knapsack_solution_destroy(dp_solution);
    knapsack_solution_destroy(greedy_solution);
    knapsack_instance_destroy(instance);

    printf("\nExample completed successfully!\n");
    return 0;
}