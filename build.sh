echo "Hello World"
export SYSTEMC_HOME="${SYSTEMC_HOME:-../systemc}"
echo $SYSTEMC_HOME
gcc --version
g++ --version
make clean
make
rm -f trace1 trace2
./program examples/bfs_6.csv -c 100000 --directmapped --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100 --tf=trace1
./program examples/bfs_6.csv -c 100000 --fullassociative --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100 --tf=trace2
