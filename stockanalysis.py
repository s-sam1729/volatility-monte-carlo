import yfinance as yf
import matplotlib.pyplot as plt

# 1. Download SPY data
# We'll get data from the start of 2023 to now
ticker = "NVDA"
data = yf.download(ticker, start="2023-01-01")

# 2. Calculate "Daily Returns" (Percent Change)
# pct_change() calculates the percentage change between the current element and a prior element.
data['Daily Return'] = data['Close'].pct_change() * 100  # Multiplied by 100 to make it a percentage

# 3. Plot the Daily Returns
plt.figure(figsize=(12, 6))
plt.plot(data.index, data['Daily Return'], label='Daily Returns', color='blue', alpha=0.7)
plt.title(f'{ticker} Daily Returns (%)')
plt.ylabel('Percent Change')
plt.xlabel('Date')
plt.axhline(0, color='black', linewidth=1, linestyle='--') # Adds a line at 0%
plt.legend()
plt.grid(True)


# Show the plot
plt.show()