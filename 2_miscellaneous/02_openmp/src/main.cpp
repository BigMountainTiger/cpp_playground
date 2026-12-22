#include <iostream>
#include <vector>
#include <omp.h>

// Flattened 1D vectors are faster and more cache-friendly than vector<vector<double>>
void matmul_omp(const std::vector<double>& A, 
                const std::vector<double>& B, 
                std::vector<double>& C, 
                int N) {

    // Distribute the outer loop (rows of A and C) across all CPU cores
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < N; ++i) {
        for (int k = 0; k < N; ++k) {
            double a_ik = A[i * N + k];
            
            // Sequential memory access across row k of B and row i of C
            for (int j = 0; j < N; ++j) {
                C[i * N + j] += a_ik * B[k * N + j];
            }
        }
    }
}

int main() {
    int N = 1024;
    std::vector<double> A(N * N, 1.0);
    std::vector<double> B(N * N, 2.0);
    std::vector<double> C(N * N, 0.0);

    matmul_omp(A, B, C, N);
    std::cout << "C[0][0] = " << C[0] << "\n";
    return 0;
}