#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include <omp.h>

const int n = 10000000;

std::vector<double> createVector() 
{
    std::vector<double> values(n);
    std::mt19937 generator(static_cast<unsigned int>(n));
    std::uniform_real_distribution<double> distribution(-static_cast<double>(n), static_cast<double>(n));

    for (int i = 0; i < n; ++i) 
    {
        values[i] = distribution(generator);
    }

    return values;
}

int main() 
{
    std::vector<double> values = createVector();

    double sum = 0.0;
    double sumSquares = 0.0;
    const double startTime = omp_get_wtime();

    #pragma omp parallel for reduction(+:sum, sumSquares) schedule(static)
    for (int i = 0; i < n; ++i) 
    {
        sum += values[i];
        sumSquares += values[i] * values[i];
    }
    const double endTime = omp_get_wtime();

    const double mean = sum / n;
    const double variance = sumSquares / n - mean * mean;
    

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "Прошло времени: " << (endTime - startTime) << '\n';
    std::cout << "Дисперсия: " << variance << '\n';
    return 0;
}