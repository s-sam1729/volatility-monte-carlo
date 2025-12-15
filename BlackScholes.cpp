#include <iostream>
#include <cmath>
#include <iomanip> // Used for formatted printing (precision)

// Structure to hold both return values similar to the Python dictionary
struct OptionPrices {
    double call;
    double put;
};

/**
 * Calculates the Cumulative Distribution Function (CDF) for the standard normal distribution.
 * Uses the error function std::erf().
 * Formula: CDF(x) = 0.5 * (1 + erf(x / sqrt(2)))
 */
double norm_cdf(double x) {
    return 0.5 * (1.0 + std::erf(x / std::sqrt(2.0)));
}

/**
 * Calculates the Black-Scholes price for European Call and Put options.
 */
OptionPrices bs_price(double S, double K, double T, double r, double sigma) {
    // Calculate d1 and d2
    // d1 = (ln(S/K) + (r + 0.5 * sigma^2) * T) / (sigma * sqrt(T))
    double d1 = (std::log(S / K) + (r + 0.5 * (sigma * sigma)) * T) / (sigma * std::sqrt(T));
    
    // d2 = d1 - sigma * sqrt(T)
    double d2 = d1 - sigma * std::sqrt(T);

    // Calculate Call Price
    // C = S * N(d1) - K * e^(-rT) * N(d2)
    double call_price = S * norm_cdf(d1) - K * std::exp(-r * T) * norm_cdf(d2);

    // Calculate Put Price
    // P = K * e^(-rT) * N(-d2) - S * N(-d1)
    double put_price = K * std::exp(-r * T) * norm_cdf(-d2) - S * norm_cdf(-d1);

    return {call_price, put_price};
}

int main() {
    // Example Parameters
    double S_0 = 100.0;   // Current Price
    double K_0 = 100.0;   // Strike Price
    double T_0 = 1.0;     // 1 Year to maturity
    double r_0 = 0.05;    // 5% Risk-free rate
    double sig_0 = 0.2;   // 20% Volatility

    // Calculate prices
    OptionPrices prices = bs_price(S_0, K_0, T_0, r_0, sig_0);

    // Output results formatted to 4 decimal places
    std::cout << std::fixed << std::setprecision(4); // Set formatting
    
    std::cout << "Underlying Price: " << std::defaultfloat << S_0 << std::endl;
    std::cout << "Strike Price:     " << K_0 << std::endl;
    std::cout << "------------------------------" << std::endl;
    std::cout << std::fixed << std::setprecision(4); // Re-apply precision for prices
    std::cout << "Call Option Price: " << prices.call << std::endl;
    std::cout << "Put Option Price:  " << prices.put << std::endl;

    return 0;
}