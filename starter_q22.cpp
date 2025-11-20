#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <iomanip>

// Compound type alias
using Signal = std::vector<double>;


/*
 generate_sparse_data: generates a sparse signal based on the student ID.
 - Parameter: student_id -- Your 10-digit student ID (e.g., 2025123456).
 - Return: A Signal vector of 6 unique double values.
 */
Signal generate_sparse_data(long long student_id) {
    Signal sparse_data;
    
    long long last_six_digits = student_id % 1000000;
    
    std::string s_digits = std::to_string(last_six_digits);
    
    while (s_digits.length() < 6) {
        s_digits.insert(0, "0");
    }

    for (char c : s_digits) {
        int digit = c - '0';
        double value = 0.0 + (static_cast<double>(digit) * 0.5);
        sparse_data.push_back(value);
    }

    return sparse_data;
}


/*
 PROBLEM 2.2
 -----------
 In this problem, you will implement another form of interpolation known as first-order interpolation or linear interpolation.
 This method operates on a downsampled 1D signal by calculating intermediate values using a linear formula.

 Mathematically, the algorithm can be expressed as follows:
 For each known sample y[k] in the sparse signal, the interpolated output is given by
    x_interp[kF+i] = y[k] + (i/F) * (y[k+1] − y[k]), for k = 0, 1, 2, ... and i = 0, 1, ..., F−1.

 At the boundary, the last sample is simply replicated F times, as in zero-order interpolation.
 */

// TODO: Implement a templated utility function to print a segment of a signal.
// The function print_signal_segment should take the following parameters:
// - const std::vector<T>& signal: the signal from which the segment will be printed.
// - size_t start_index: the starting index of the segment.
// - size_t count: the number of elements to print from the segment.
template <typename T>
void print_signal_segment(const std::vector<T>& signal, size_t start_index, size_t count) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "[";
    
    size_t end_index = std::min(start_index + count, signal.size());
    for (size_t i = start_index; i < end_index; ++i) {
        std::cout << signal[i];
        if (i < end_index - 1) {
            std::cout << ", ";
        }
    }

    std::cout << "]" << std::endl;
}

// TODO: Implement a templated class for first-order interpolation.
// The class, named LinearInterpolator, should include:
// - A private member variable named factor_: represents the interpolation factor F.
// - A public member function named interpolate: performs the first-order interpolation.
template <typename T>
class LinearInterpolator {
    
private:
    int factor_; // Represents the interpolation factor F

public:
    LinearInterpolator(int f) : factor_(f) {
        if (factor_ < 1) {
            factor_ = 1;
        }
    }
    
    std::vector<T> interpolate(const std::vector<T>& sparse_signal) {
        if (sparse_signal.empty()) return {};

        std::vector<T> reconstructed_signal;
        size_t n = sparse_signal.size();

        // Reserve space for efficiency
        reconstructed_signal.reserve(n * factor_);
        
        double d_factor = static_cast<double>(factor_);

        // Outer loop (k) iterates through each sample in the sparse signal
        for (size_t k = 0; k < n; ++k) {
            
            // Check for the boundary case (last sample)
            if (k == n - 1) {
                // At the boundary, just replicate the last sample F times
                T y_k = sparse_signal[k];
                for (int i = 0; i < factor_; ++i) {
                    reconstructed_signal.push_back(y_k);
                }
            } else {
                // Not at the boundary, apply the linear formula
                T y_k = sparse_signal[k];
                T y_k_plus_1 = sparse_signal[k + 1];
                T diff = y_k_plus_1 - y_k;

                // Inner loop (i) calculates the intermediate values
                for (int i = 0; i < factor_; ++i) {
                    // Calculate i/F using floating-point math
                    double i_over_F = static_cast<double>(i) / d_factor;
                    
                    // x_interp[kF+i] = y[k] + (i/F) * (y[k+1] - y[k])
                    T interpolated_value = y_k + static_cast<T>(i_over_F * diff);
                    reconstructed_signal.push_back(interpolated_value);
                }
            }
        }
        
        return reconstructed_signal;
    }
};


int main() {
    // Student ID: Replace XXXXXXXXXX with your 10-digit student ID (e.g., 2025123456).
    long long student_id = 2025150009LL;
    
    // Interpolation factor (fixed to F = 4 for this problem.)
    const int F = 4;

    // Generate the unique sparse input data based on your student ID.
    Signal sparse_data = generate_sparse_data(student_id);

    std::cout << "--- Problem 2.2: Linear Interpolation ---\n";
    std::cout << "Student ID: " << student_id << " | Factor (F): " << F << std::endl;
    
    // 1. Print sparse input
    std::cout << "\n1. Sparse input signal (6 samples):\n";
    print_signal_segment(sparse_data, 0, sparse_data.size());

    // Perform linear interpolation on the sparse signal.
    LinearInterpolator<double> lin_interpolator(F);
    Signal linear_data = lin_interpolator.interpolate(sparse_data);

    std::cout << "\n2. Linear interpolated signal:\n";
    print_signal_segment(linear_data, 0, linear_data.size());

    return 0;
}