# Passerelle et compteur simulé : compilés à la construction de l'image.
FROM debian:bookworm-slim AS build
RUN apt-get update && apt-get install -y --no-install-recommends g++ cmake make && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY . .
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j && ctest --test-dir build --output-on-failure

FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends tzdata && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY --from=build /src/build/sobrio-gateway /src/build/compteur-simule /usr/local/bin/
COPY registres.conf ./
ENV TZ=Europe/Paris
CMD ["sobrio-gateway"]
