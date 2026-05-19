FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    g++ \
    cmake \
    build-essential \
    make \
    libssl-dev \
    libmysqlcppconn-dev \
    libargon2-dev \
    wget \
    git \
    pkg-config \
    ca-certificates

WORKDIR /app

COPY . .

RUN cmake -B build
RUN cmake --build build

EXPOSE 8080

CMD ["./build/Weather_App"]
