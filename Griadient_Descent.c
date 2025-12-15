#include <stdio.h>
#include <math.h>

int main() {
    // 1. Initialize parameters
    double x = 10.0;            // Starting guess (can be any number)
    double learning_rate = 0.15; // Step size (alpha)
    int iterations = 50;        // How many times to update

    printf("Starting at x = %f\n", x);
    printf("----------------------------\n");

    // 2. Gradient Descent Loop
    for (int i = 0; i < iterations; i++) {
        // Calculate the gradient (derivative of x^2 is 2x)
        double gradient = 2 * x;

        // Update x by moving against the gradient
        x = x - (learning_rate * gradient);

        // Print progress
        printf("Iteration %d: x = %f, f(x) = %f\n", i + 1, x, x * x);
    }

    printf("----------------------------\n");
    printf("Local minimum occurs at x ≈ %f\n", x);

    return 0;
}