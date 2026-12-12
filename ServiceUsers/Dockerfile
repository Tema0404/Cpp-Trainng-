FROM dalogik/qt-docker:qt6.10.3-linux64-gcc

WORKDIR /src
COPY . .

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release
RUN cmake --build build --parallel $(nproc)

# Перенос бинарника в чистую папку
RUN mkdir /app && cp /src/build/ServiceUsers /app/

WORKDIR /app
ENV DB_PATH=/data/dbUsers.db
EXPOSE 8071

CMD ["sh", "-c", "mkdir -p /data; exec ./ServiceUsers"]
