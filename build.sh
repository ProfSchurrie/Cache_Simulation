echo "Hello World"
export SYSTEMC_HOME="${SYSTEMC_HOME:-../systemc}"
echo $SYSTEMC_HOME
gcc --version
g++ --version
make clean
make
rm -rf trace1 trace2
./program test.csv --directmapped --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100 --tf=trace1
./program test.csv --fullassociative --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100 --tf=trace2
