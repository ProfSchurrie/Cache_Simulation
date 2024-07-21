echo "Hello World"
export SYSTEMC_HOME="${SYSTEMC_HOME:-../systemc}"
echo $SYSTEMC_HOME
gcc --version
g++ --version
make clean
make
rm -f trace1 trace2
./program examples/bfs_3.csv --directmapped --cacheline-size 4 --cachelines 2 | tail -n 8
./program examples/bfs_3.csv --fullassociative --cacheline-size 4 --cachelines 2 | tail -n 8

./program examples/bfs_3.csv --directmapped --cacheline-size 4 --cachelines 4 | tail -n 8
./program examples/bfs_3.csv --fullassociative --cacheline-size 4 --cachelines 4 | tail -n 8

./program examples/bfs_3.csv --directmapped --cacheline-size 4 --cachelines 8 | tail -n 8
./program examples/bfs_3.csv --fullassociative --cacheline-size 4 --cachelines 8 | tail -n 8

./program examples/bfs_3.csv --directmapped --cacheline-size 4 --cachelines 16 | tail -n 8
./program examples/bfs_3.csv --fullassociative --cacheline-size 4 --cachelines 16 | tail -n 8

./program examples/bfs_3.csv --directmapped --cacheline-size 4 --cachelines 32 | tail -n 8
./program examples/bfs_3.csv --fullassociative --cacheline-size 4 --cachelines 32 | tail -n 8

./program examples/bfs_3.csv --directmapped --cacheline-size 4 --cachelines 64 | tail -n 8
./program examples/bfs_3.csv --fullassociative --cacheline-size 4 --cachelines 64 | tail -n 8

./program examples/bfs_3.csv --directmapped --cacheline-size 4 --cachelines 128 | tail -n 8
./program examples/bfs_3.csv --fullassociative --cacheline-size 4 --cachelines 128 | tail -n 8

./program examples/bfs_3.csv --directmapped --cacheline-size 4 --cachelines 256 | tail -n 8
./program examples/bfs_3.csv --fullassociative --cacheline-size 4 --cachelines 256 | tail -n 8

./program examples/bfs_3.csv --directmapped --cacheline-size 4 --cachelines 512 | tail -n 8
./program examples/bfs_3.csv --fullassociative --cacheline-size 4 --cachelines 512 | tail -n 8
