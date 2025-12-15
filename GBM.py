import numpy as np
import matplotlib.pyplot as plt

def simulate_stock_price(S0, T, mu, sigma, steps):
    """
    Simulates a stock price path using Geometric Brownian Motion.
    
    Parameters:
    S0    : Initial stock price
    T     : Time horizon in years (e.g., 1 for one year)
    mu    : Expected annual return (drift)
    sigma : Annual volatility (standard deviation)
    steps : Number of time steps (e.g., 252 for daily trading days)
    """
    
    # Define the time increment (dt)
    dt = T / steps
    
    # Generate the time array for the x-axis
    t = np.linspace(0, T, steps + 1)
    
    # Initialize the price array
    # We create an array of zeros and set the first value to S0
    prices = np.zeros(steps + 1)
    prices[0] = S0
    
    # Generate random shocks (Z) using numpy.random.normal
    # We generate 'steps' number of random values from a standard normal dist.
    shock = np.random.normal(loc=0, scale=1, size=steps)
    
    # Calculate the price path
    # We iterate to calculate S_t based on S_{t-1}
    for i in range(1, steps + 1):
        drift = (mu - 0.5 * sigma**2) * dt
        diffusion = sigma * np.sqrt(dt) * shock[i-1]
        
        # Apply the formula
        prices[i] = prices[i-1] * np.exp(drift + diffusion)
        
    return t, prices

# --- Configuration ---
initial_price = 100    # Start at $100
time_horizon = 1       # Simulate for 1 year
drift = 0.08           # 8% expected return
volatility = 0.20      # 20% volatility
n_steps = 252          # 252 trading days in a year

# Run Simulation
time, price_path = simulate_stock_price(initial_price, time_horizon, drift, volatility, n_steps)

# --- Visualization ---
plt.figure(figsize=(10, 6))
plt.plot(time, price_path, color='blue', linewidth=1.5)
plt.title(f'Geometric Brownian Motion Simulation\n(Mu: {drift}, Sigma: {volatility})')
plt.xlabel('Time (Years)')
plt.ylabel('Stock Price ($)')
plt.grid(True, linestyle='--', alpha=0.6)
plt.show()