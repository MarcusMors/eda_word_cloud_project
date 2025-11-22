// #define KFR_EXTENDED_TESTS  // May be needed for some builds
#include <iostream>
#include <kfr/dft.hpp>
#include <kfr/dsp.hpp>
#include <kfr/kfr.h>
#include <random>

using namespace kfr;
using namespace std;

/*
// Create some data
univector<double> signal(1000);

// Common DSP operations:
auto rms_value = rms(signal);        // Root Mean Square
auto mean_value = mean(signal);      // Average
auto max_value = max(signal);        // Maximum value
auto min_value = min(signal);        // Minimum value

// Generate signals
auto sine_wave = sin(linspace(0.0, 6.28, 1000));  // Sine wave

*/
void app()
{
  string token;
  while (cin >> token) {}
}


int main()
{
  constexpr size_t size = 1024;

  // Simple test without complex FFT first
  univector<double> input_data(size);
  univector<string> dict{
#embed "./keys_to_embed.txt"
  };

  random_device rd;
  mt19937 gen(rd());
  uniform_real_distribution<double> dist(0.0, 1000.0);

  for (size_t i = 0; i < size; ++i) { input_data[i] = dist(gen); }

  cout << "Data created successfully. First value: " << input_data[0] << endl;

  // Try a simple DSP operation first to test basic functionality
  auto result = rms(input_data);
  cout << "RMS of data: " << result << endl;

  return 0;
}