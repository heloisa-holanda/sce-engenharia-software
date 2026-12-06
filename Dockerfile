
FROM ubuntu:24.04

RUN apt-get update && apt-get install -y \
    gcc \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY sce_v1.c .
COPY sqlite3.c .
COPY sqlite3.h .

RUN gcc sce_v1.c sqlite3.c -o sce && mkdir -p /dados

COPY estoque.db /dados/estoque.db

WORKDIR /dados

CMD ["/app/sce"]