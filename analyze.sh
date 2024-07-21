./program examples/bfs_150.csv -c 100000000 --directmapped --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100 | tail -n 8 > analyze.txt
./program examples/bfs_150.csv -c 100000000 --directmapped --cacheline-size 8 --cachelines 64 --cache-latency 20 --memory-latency 100 | tail -n 8 >> analyze.txt
./program examples/bfs_150.csv -c 100000000 --directmapped --cacheline-size 8 --cachelines 128 --cache-latency 20 --memory-latency 100 | tail -n 8 >> analyze.txt

./program examples/bfs_150.csv -c 100000000 --fullassociative --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100 | tail -n 8 >> analyze.txt
./program examples/bfs_150.csv -c 100000000 --fullassociative --cacheline-size 8 --cachelines 64 --cache-latency 20 --memory-latency 100 | tail -n 8 >> analyze.txt
./program examples/bfs_150.csv -c 100000000 --fullassociative --cacheline-size 8 --cachelines 128 --cache-latency 20 --memory-latency 100 | tail -n 8 >> analyze.txt
