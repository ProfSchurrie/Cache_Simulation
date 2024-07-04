docker build -t gra .
docker run -it --rm -v "./:/assignment" gra bash build.sh
