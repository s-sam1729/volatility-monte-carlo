import numpy as np
from scipy.stats import norm

def bs_price(S, K, T, r, sigma):
    """
    Calculates the Black-Scholes price for a European Call and Put option.

    Parameters:
    S : float - Current stock price
    K : float - Strike price
    T : float - Time to maturity (in years)
    r : float - Risk-free interest rate (decimal, e.g., 0.05 for 5%)
    sigma : float - Volatility of the underlying asset (decimal, e.g., 0.2 for 20%)

    Returns:
    dict - A dictionary containing 'call' and 'put' prices.
    """
    
    # Calculate d1 and d2
    d1 = (np.log(S / K) + (r + 0.5 * sigma ** 2) * T) / (sigma * np.sqrt(T))
    d2 = d1 - sigma * np.sqrt(T)
    
    # Calculate Call Price
    call_price = S * norm.cdf(d1) - K * np.exp(-r * T) * norm.cdf(d2)
    
    # Calculate Put Price
    put_price = K * np.exp(-r * T) * norm.cdf(-d2) - S * norm.cdf(-d1)
    
    return {
        "call": call_price,
        "put": put_price
    }

# --- Example Usage ---
if __name__ == "__main__":
    # Example Parameters
    S_0 = 100    # Current Price
    K_0 = 100    # Strike Price (At-the-money)
    T_0 = 1      # 1 Year to maturity
    r_0 = 0.05   # 5% Risk-free rate
    sig_0 = 0.2  # 20% Volatility

    prices = bs_price(S_0, K_0, T_0, r_0, sig_0)

    print(f"Underlying Price: {S_0}")
    print(f"Strike Price:     {K_0}")
    print("-" * 30)
    print(f"Call Option Price: {prices['call']:.4f}")
    print(f"Put Option Price:  {prices['put']:.4f}")