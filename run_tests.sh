#!/bin/bash

echo "=== DBMS Test and Coverage Runner ==="

# Создаем папку build если не существует
mkdir -p build
cd build

echo "1. Configuring project..."
cmake ..

echo "2. Building project..."
make -j4

echo "3. Running tests..."
./tests

echo "4. Running benchmarks..."
./benchmarks

echo "5. Generating coverage report..."
make coverage

echo "6. Opening coverage report..."
if command -v xdg-open > /dev/null; then
    xdg-open ../coverage_report/index.html
elif command -v open > /dev/null; then
    open ../coverage_report/index.html
else
    echo "Coverage report generated at: coverage_report/index.html"
fi

echo "=== All tasks completed ==="
echo "Coverage report: coverage_report/index.html"
echo "Test executable: build/tests"
echo "Benchmark executable: build/benchmarks"
echo "Main executable: build/dbms"
