echo "Hello World"
export SYSTEMC_HOME="${SYSTEMC_HOME:-../systemc}"
echo $SYSTEMC_HOME
gcc --version
g++ --version
make clean
make
rm -f trace1 trace2

./program examples/bfs_6.csv -c 10000000 --directmapped --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100
./program examples/bfs_6.csv -c 10000000 --fullassociative --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100

./program examples/dfs_10.csv -c 10000000 --directmapped --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100
./program examples/dfs_10.csv -c 10000000 --fullassociative --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100
