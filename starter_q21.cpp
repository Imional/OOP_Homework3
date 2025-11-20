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
 PROBLEM 2.1
 -----------
 In this problem, you will implement the simplest form of interpolation known as zero-order interpolation.
 This method operates on a downsampled 1D signal by replicating each sample multiple times to produce an upsampled version.
 Due to its replication-based mechanism, it is also referred to as staircase interpolation or nearest-neighbor interpolation.

 Mathematically, the algorithm can be expressed as follows:
 For each known sample y[k] in the sparse signal, the interpolated output holds this value constant for the next F samples:
    x_interp​[kF+i] = y[k], for k = 0, 1, 2, ... and i = 0, 1, ..., F−1.
 
 For instance, if the sparse signal is [0.0, 3.0, 5.0] and F = 3, then the interpolated signal would be [0.0, 0.0, 0.0, 3.0, 3.0, 3.0, 5.0, 5.0, 5.0].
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


// TODO: Implement a templated class for zero-order interpolation.
// The class, named ZeroOrderInterpolator, should include:
// - A private member variable named factor_: represents the interpolation factor F.
// - A public member function named interpolate: performs the zero-order interpolation.
template <typename T>
class ZeroOrderInterpolator {

private:
    int factor_; // Represents the interpolation factor F

public:
    ZeroOrderInterpolator(int f) : factor_(f) {
        if (factor_ < 1) {
            factor_ = 1;
        }
    }

    std::vector<T> interpolate(const std::vector<T>& sparse_signal) {
        std::vector<T> reconstructed_signal;
        if (sparse_signal.empty()) return reconstructed_signal;
        
        // Reserve space for efficiency
        reconstructed_signal.reserve(sparse_signal.size() * factor_);

        for (const T& sample_y_k : sparse_signal) {
            for (int i = 0; i < factor_; ++i) {
                reconstructed_signal.push_back(sample_y_k);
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

    std::cout << "--- Problem 2.1: Zero-Order Interpolation ---\n";
    std::cout << "Student ID: " << student_id << " | Factor (F): " << F << std::endl;
    
    // 1. Print sparse input
    std::cout << "\n1. Sparse input signal (6 samples):\n";
    print_signal_segment(sparse_data, 0, sparse_data.size());

    // Perform zero-order interpolation on the sparse signal.
    ZeroOrderInterpolator<double> zo_interpolator(F);
    Signal zo_data = zo_interpolator.interpolate(sparse_data);

    std::cout << "\n2. Zero-order interpolated signal:\n";
    print_signal_segment(zo_data, 0, zo_data.size());

    return 0;
}