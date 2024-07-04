# ---------------------------------------
# Taken from https://zulip.in.tum.de/#narrow/stream/2434-GRA-24S-Projektphase---Systemdesign/topic/SystemC.20installation.20auf.20GitHub.20Actions/near/1572663
# ---------------------------------------

FROM python

WORKDIR /
RUN apt update && apt upgrade -y
RUN apt install -y gcc clang cmake g++ git build-essential clang-tidy clang-format
RUN python -m pip install --upgrade pip build

WORKDIR /
RUN wget http://accellera.org/images/downloads/standards/systemc/systemc-2.3.3.tar.gz
RUN tar -xvzf systemc-2.3.3.tar.gz
RUN mv systemc-2.3.3 systemc
WORKDIR /systemc
RUN mkdir objdir \
    && cd objdir \
    && export CXX=g++ \
    && ../configure 'CXXFLAGS=-std=c++14' --prefix=/usr/local --with-unix-layout \
    && make -j \
    && make install \
    && cd .. \
    && rm -rf objdir

ENV SYSTEMC_HOME /usr/local/lib
ENV LD_LIBRARY_PATH /usr/local/lib

RUN mkdir /assignment
WORKDIR /assignment

CMD ["bash"]
