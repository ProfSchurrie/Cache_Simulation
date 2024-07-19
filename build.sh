echo "Hello World"
export SYSTEMC_HOME="${SYSTEMC_HOME:-../systemc}"
echo $SYSTEMC_HOME
gcc --version
g++ --version
make clean
make
./program test.csv --directmapped --cacheline-size 8 --cachelines 4 --cache-latency 20 --memory-latency 100 | grep request21
./program test.csv --fullassociative --cacheline-size 8 --cachelines 4 --cache-latency 20 --memory-latency 100 | grep request21
