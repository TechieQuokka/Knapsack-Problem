#include "../include/knapsack.h"

void print_menu(void) {
    printf("\n=== Knapsack Problem Solver ===\n");
    printf("1. Load instance from file\n");
    printf("2. Create random instance\n");
    printf("3. Add items manually\n");
    printf("4. Solve with Dynamic Programming\n");
    printf("5. Solve with DP Optimized\n");
    printf("6. Solve with Greedy (Ratio)\n");
    printf("7. Solve with Greedy (Value)\n");
    printf("8. Solve with Greedy (Weight)\n");
    printf("9. Solve with Branch & Bound\n");
    printf("10. Compare all algorithms\n");
    printf("11. Show instance info\n");
    printf("12. Show items table\n");
    printf("13. Save last solution\n");
    printf("14. Enable/Disable performance tracking\n");
    printf("0. Exit\n");
    printf("================================\n");
    printf("Enter your choice: ");
}

KnapsackInstance* create_manual_instance(void) {
    int num_items, capacity;

    printf("Enter number of items: ");
    if (scanf("%d", &num_items) != 1 || num_items <= 0) {
        printf("Invalid number of items.\n");
        return NULL;
    }

    printf("Enter knapsack capacity: ");
    if (scanf("%d", &capacity) != 1 || capacity <= 0) {
        printf("Invalid capacity.\n");
        return NULL;
    }

    KnapsackInstance* instance = knapsack_instance_create(num_items, capacity);
    if (!instance) {
        printf("Error creating instance.\n");
        return NULL;
    }

    printf("Enter weight and value for each item:\n");
    for (int i = 0; i < num_items; i++) {
        int weight, value;
        printf("Item %d - Weight: ", i + 1);
        if (scanf("%d", &weight) != 1 || weight <= 0) {
            printf("Invalid weight.\n");
            knapsack_instance_destroy(instance);
            return NULL;
        }

        printf("Item %d - Value: ", i + 1);
        if (scanf("%d", &value) != 1 || value <= 0) {
            printf("Invalid value.\n");
            knapsack_instance_destroy(instance);
            return NULL;
        }

        KnapsackError error = knapsack_instance_add_item(instance, weight, value);
        if (error != KNAPSACK_SUCCESS) {
            printf("Error adding item %d.\n", i + 1);
            knapsack_instance_destroy(instance);
            return NULL;
        }
    }

    strcpy(instance->name, "Manual Instance");
    return instance;
}

void compare_all_algorithms(const KnapsackInstance* instance) {
    if (!instance) {
        printf("No instance loaded.\n");
        return;
    }

    printf("\n=== Algorithm Comparison ===\n");

    KnapsackSolution* solutions[6];
    const char* algorithm_names[] = {
        "Dynamic Programming",
        "DP Optimized",
        "Greedy (Ratio)",
        "Greedy (Value)",
        "Greedy (Weight)",
        "Branch & Bound"
    };

    solutions[0] = knapsack_solve_dp(instance);
    solutions[1] = knapsack_solve_dp_optimized(instance);
    solutions[2] = knapsack_solve_greedy(instance, GREEDY_BY_RATIO);
    solutions[3] = knapsack_solve_greedy(instance, GREEDY_BY_VALUE);
    solutions[4] = knapsack_solve_greedy(instance, GREEDY_BY_WEIGHT);
    solutions[5] = knapsack_solve_branch_bound(instance);

    printf("\nAlgorithm\t\tValue\tWeight\tTime(ms)\tOptimal\n");
    printf("--------------------------------------------------------\n");

    for (int i = 0; i < 6; i++) {
        if (solutions[i]) {
            printf("%-20s\t%d\t%d\t%.3f\t\t%s\n",
                   algorithm_names[i],
                   solutions[i]->total_value,
                   solutions[i]->total_weight,
                   solutions[i]->solve_time,
                   solutions[i]->is_optimal ? "Yes" : "No");
        } else {
            printf("%-20s\t--\t--\t--\t\t--\n", algorithm_names[i]);
        }
    }

    printf("--------------------------------------------------------\n");

    int best_value = 0;
    int best_algorithm = -1;
    for (int i = 0; i < 6; i++) {
        if (solutions[i] && solutions[i]->total_value > best_value) {
            best_value = solutions[i]->total_value;
            best_algorithm = i;
        }
    }

    if (best_algorithm != -1) {
        printf("Best solution: %s with value %d\n",
               algorithm_names[best_algorithm], best_value);
    }

    for (int i = 0; i < 6; i++) {
        knapsack_solution_destroy(solutions[i]);
    }
}

int main(void) {
    KnapsackInstance* instance = NULL;
    KnapsackSolution* last_solution = NULL;
    int performance_tracking = 0;

    printf("Welcome to Knapsack Problem Solver!\n");
    printf("This program implements various algorithms to solve the 0-1 Knapsack Problem.\n");

    int choice;
    do {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                char filename[256];
                printf("Enter filename: ");
                if (scanf("%255s", filename) == 1) {
                    KnapsackInstance* new_instance = knapsack_load_from_file(filename);
                    if (new_instance) {
                        knapsack_instance_destroy(instance);
                        instance = new_instance;
                        printf("Instance loaded successfully.\n");
                    }
                }
                break;
            }

            case 2: {
                int num_items, capacity, max_weight, max_value;
                printf("Enter number of items: ");
                scanf("%d", &num_items);
                printf("Enter capacity: ");
                scanf("%d", &capacity);
                printf("Enter maximum weight per item: ");
                scanf("%d", &max_weight);
                printf("Enter maximum value per item: ");
                scanf("%d", &max_value);

                KnapsackInstance* new_instance = knapsack_generate_random_instance(
                    num_items, capacity, max_weight, max_value);
                if (new_instance) {
                    knapsack_instance_destroy(instance);
                    instance = new_instance;
                    printf("Random instance created successfully.\n");
                }
                break;
            }

            case 3: {
                KnapsackInstance* new_instance = create_manual_instance();
                if (new_instance) {
                    knapsack_instance_destroy(instance);
                    instance = new_instance;
                    printf("Manual instance created successfully.\n");
                }
                break;
            }

            case 4: {
                if (instance) {
                    knapsack_solution_destroy(last_solution);
                    last_solution = knapsack_solve_dp(instance);
                    if (last_solution) {
                        knapsack_solution_print(last_solution, instance);
                    }
                } else {
                    printf("No instance loaded.\n");
                }
                break;
            }

            case 5: {
                if (instance) {
                    knapsack_solution_destroy(last_solution);
                    last_solution = knapsack_solve_dp_optimized(instance);
                    if (last_solution) {
                        knapsack_solution_print(last_solution, instance);
                    }
                } else {
                    printf("No instance loaded.\n");
                }
                break;
            }

            case 6: {
                if (instance) {
                    knapsack_solution_destroy(last_solution);
                    last_solution = knapsack_solve_greedy(instance, GREEDY_BY_RATIO);
                    if (last_solution) {
                        knapsack_solution_print(last_solution, instance);
                    }
                } else {
                    printf("No instance loaded.\n");
                }
                break;
            }

            case 7: {
                if (instance) {
                    knapsack_solution_destroy(last_solution);
                    last_solution = knapsack_solve_greedy(instance, GREEDY_BY_VALUE);
                    if (last_solution) {
                        knapsack_solution_print(last_solution, instance);
                    }
                } else {
                    printf("No instance loaded.\n");
                }
                break;
            }

            case 8: {
                if (instance) {
                    knapsack_solution_destroy(last_solution);
                    last_solution = knapsack_solve_greedy(instance, GREEDY_BY_WEIGHT);
                    if (last_solution) {
                        knapsack_solution_print(last_solution, instance);
                    }
                } else {
                    printf("No instance loaded.\n");
                }
                break;
            }

            case 9: {
                if (instance) {
                    knapsack_solution_destroy(last_solution);
                    last_solution = knapsack_solve_branch_bound(instance);
                    if (last_solution) {
                        knapsack_solution_print(last_solution, instance);
                    }
                } else {
                    printf("No instance loaded.\n");
                }
                break;
            }

            case 10: {
                if (instance) {
                    compare_all_algorithms(instance);
                } else {
                    printf("No instance loaded.\n");
                }
                break;
            }

            case 11: {
                if (instance) {
                    knapsack_print_instance_info(instance);
                } else {
                    printf("No instance loaded.\n");
                }
                break;
            }

            case 12: {
                if (instance) {
                    knapsack_print_items_table(instance);
                } else {
                    printf("No instance loaded.\n");
                }
                break;
            }

            case 13: {
                if (last_solution && instance) {
                    char filename[256];
                    printf("Enter filename to save: ");
                    if (scanf("%255s", filename) == 1) {
                        knapsack_save_solution_to_file(last_solution, instance, filename);
                    }
                } else {
                    printf("No solution to save.\n");
                }
                break;
            }

            case 14: {
                if (performance_tracking) {
                    knapsack_disable_performance_tracking();
                    performance_tracking = 0;
                } else {
                    knapsack_enable_performance_tracking();
                    performance_tracking = 1;
                }
                break;
            }

            case 0:
                printf("Thank you for using Knapsack Problem Solver!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 0);

    knapsack_instance_destroy(instance);
    knapsack_solution_destroy(last_solution);

    return 0;
}