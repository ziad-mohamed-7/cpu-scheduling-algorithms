# Use the official GCC image to compile C++ code
FROM alpine:latest

# set working directory 
WORKDIR /app

# copy source files & Makefile to the container
COPY . .

# install build dependencies
RUN apk add --no-cache build-base

# compile code
RUN make

# remove build dependencies to reduce image size
RUN apk del build-base \
    && apk add --no-cache libstdc++

# run program when the container starts (allows piping input directly)
CMD ["./lab7"]
