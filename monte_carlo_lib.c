#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifdef _WIN32
    #define EXPORT __declspec(dllexport)
#else
    #define EXPORT
#endif

// Box-Muller with state reset handling
double box_muller() {
    double x1, x2, w, y1;
    static double y2;
    static int use_last = 0;

    if (use_last) {
        y1 = y2;
        use_last = 0;
    } else {
        do {
            x1 = 2.0 * ((double)rand() / RAND_MAX) - 1.0;
            x2 = 2.0 * ((double)rand() / RAND_MAX) - 1.0;
            w = x1 * x1 + x2 * x2;
        } while (w >= 1.0 || w == 0.0);
        w = sqrt((-2.0 * log(w)) / w);
        y1 = x1 * w;
        y2 = x2 * w;
        use_last = 1;
    }
    return y1;
}

double max_val(double a, double b) {
    return (a > b) ? a : b;
}

// Main Simulation Function
// Updated to accept 'int seed' for Common Random Numbers (CRN)
EXPORT void run_simulation(double S0, double K, double r, double sigma, double T, int steps, int sims, int seed, double* results) {
    
    // Set the seed explicitly. This is crucial for calculating Delta.
    srand(seed); 

    double dt = T / steps;
    double drift = (r - 0.5 * sigma * sigma) * dt;
    double vol_sqrt_dt = sigma * sqrt(dt);

    double sum_call = 0.0;
    double sum_put = 0.0;
    double sum_asian = 0.0;

    for (int i = 0; i < sims; i++) {
        double S = S0;
        
        // Asian Option Logic: Average includes the starting price S0 [cite: 306]
        double S_sum = S0; 

        for (int j = 0; j < steps; j++) {
            double Z = box_muller();
            // Exact Lognormal update [cite: 191]
            S = S * exp(drift + vol_sqrt_dt * Z);
            S_sum += S;
        }

        // European Payoffs
        sum_call += max_val(S - K, 0.0);
        sum_put  += max_val(K - S, 0.0);
        
        // Asian Payoff: Average of (Steps + 1) points
        double S_avg = S_sum / (steps + 1.0);
        sum_asian += max_val(S_avg - K, 0.0);
    }

    double discount = exp(-r * T);
    
    // Store results: [0]=Call, [1]=Put, [2]=Asian Call
    results[0] = (sum_call / sims) * discount;
    results[1] = (sum_put / sims) * discount;
    results[2] = (sum_asian / sims) * discount;
}