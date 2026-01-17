#include <LinearRegression.h>
#include <iostream>

LinearRegression::LinearRegression(LinearRegressionConfig config) : config_(config)
{
}

LinearRegressionResult LinearRegression::execute(const Array2D &data)
{
  std::cout << "Running linear regression" << std::endl;
  return LinearRegressionResult();
}