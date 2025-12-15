#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Structure to hold option parameters
typedef struct {
    double S0;      // Initial Asset Price
    double K;       // Strike Price
    double r;       // Risk-free interest rate
    double sigma;   // Volatility
    double T;       // Time to maturity (years)
    int steps;      // Number of time steps
    int sims;       // Number of simulations
} OptionParams;

// Function to generate Standard Normal (Gaussian) variable N(0,1)
// Implements the Box-Muller method 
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
        } while (w >= 1.0 || w == 0.0); // Ensure w is within (0, 1)

        w = sqrt((-2.0 * log(w)) / w);
        y1 = x1 * w; // 
        y2 = x2 * w;
        use_last = 1;
    }
    return y1;
}

// Function to calculate max(a, b)
double max_val(double a, double b) {
    return (a > b) ? a : b;
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Parameters based on the PDF examples (Figure 29.1 and 29.2)
    // S=100, K=105, r=5%, vol=20%, T=1 year [cite: 42, 169]
    OptionParams p;
    p.S0 = 100.0;
    p.K = 105.0;
    p.r = 0.05;
    p.sigma = 0.20;
    p.T = 1.0;
    p.steps = 1000;        // 100 steps (dt = 0.01) [cite: 4]
    p.sims = 100000;      // Higher N reduces error by O(N^-1/2) 

    double dt = p.T / p.steps;
    double drift = (p.r - 0.5 * p.sigma * p.sigma) * dt;
    double vol_sqrt_dt = p.sigma * sqrt(dt);

    double sum_call_payoff = 0.0;
    double sum_put_payoff = 0.0;
    double sum_asian_payoff = 0.0;

    printf("Starting Monte Carlo Simulation...\n");
    printf("Simulations: %d | Steps: %d\n", p.sims, p.steps);
    printf("Asset: %.2f | Strike: %.2f | Vol: %.0f%% | Rate: %.0f%%\n\n", 
            p.S0, p.K, p.sigma*100, p.r*100);

    for (int i = 0; i < p.sims; i++) {
        double S = p.S0;
        double S_sum = p.S0; // To track average for Asian Option

        // Generate Path
        for (int j = 0; j < p.steps; j++) {
            double Z = box_muller();
            
            // Exact Lognormal Update 
            // S(t+dt) = S(t) * exp((r - 0.5*sigma^2)dt + sigma*sqrt(dt)*Z)
            S = S * exp(drift + vol_sqrt_dt * Z);
            
            // Accumulate price for Asian Option average
            // Note: Asian options depend on the path history 
            S_sum += S;
        }

        // 1. Calculate European Call/Put Payoff (depends only on final S)
        // Call Payoff = max(S - K, 0) [cite: 121]
        sum_call_payoff += max_val(S - p.K, 0.0);
        
        // Put Payoff = max(K - S, 0) [cite: 122]
        sum_put_payoff += max_val(p.K - S, 0.0);

        // 2. Calculate Asian Call Payoff (depends on Average S)
        // Payoff = max(Average(S) - K, 0) 
        double S_avg = S_sum / p.steps;
        sum_asian_payoff += max_val(S_avg - p.K, 0.0);
    }

    // Discount the average payoffs to Present Value (PV)
    // PV = exp(-rT) * E[Payoff] 
    double discount_factor = exp(-p.r * p.T);
    
    double call_price = (sum_call_payoff / p.sims) * discount_factor;
    double put_price = (sum_put_payoff / p.sims) * discount_factor;
    double asian_price = (sum_asian_payoff / p.sims) * discount_factor;

    // Output results
    printf("--- Results ---\n");
    printf("European Call Price: %.4f (Ref approx: 8.02)\n", call_price); // Ref [cite: 148]
    printf("European Put Price:  %.4f (Ref approx: 7.90)\n", put_price);  // Ref [cite: 162]
    printf("Asian Call Price:    %.4f (Ref approx: 4.55)\n", asian_price);// Ref [cite: 355]
    
    return 0;
}