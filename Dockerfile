#FROM alpine:3.20 AS builder
#LABEL authors="taha"
#
## Install dependencies
#RUN apk update
#RUN apk add --no-cache \
#    build-base \
#    cmake \
#    python3 \
#    py3-pip \
#    git \
#    linux-headers
## Virtual environement for conan
#RUN python3 -m venv /opt/venv
## No need to activate the env for each cmd, by making this the path for all following cmds
#ENV PATH="/opt/venv/bin:$PATH"
### Install Replxx
#WORKDIR /app
#RUN git clone https://github.com/AmokHuginnsson/replxx.git
#RUN cd replxx
#RUN mkdir build && cd build
#RUN cmake ..
#RUN make
#RUN sudo make install #/usr/local


# syntax=docker/dockerfile:1

# ---- Build stage ----
FROM alpine:3.20 AS builder

# Base build utilities and headers
RUN apk add --no-cache \
    build-base \
    cmake \
    git \
    linux-headers \
    ncurses-dev \
    python3 \
    py3-pip

# Create a Python virtual environment for tooling (e.g., Conan or custom scripts)
ENV VENV=/opt/venv
RUN python3 -m venv "$VENV"
ENV PATH="$VENV/bin:$PATH"

# Optionally install build tooling in the venv (comment out what you don't need)
# Using pip with no cache to keep layers smaller
RUN pip install --no-cache-dir --upgrade pip \
    && pip install --no-cache-dir conan

# Build and install replxx from source into /usr/local
WORKDIR /tmp
RUN git clone --depth=1 https://github.com/AmokHuginnsson/replxx.git
WORKDIR /tmp/replxx
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
 && cmake --build build -j \
 && cmake --install build

# Build the project
WORKDIR /src
COPY . /src
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
 && cmake --build build -j


# ---- Runtime stage ----
FROM alpine:3.20 AS runtime

# Runtime dependencies:
# - libstdc++ for C++ runtime
# - ncurses-libs for replxx terminal handling
RUN apk add --no-cache \
    libstdc++ \
    ncurses-libs

# Create a non-root user
RUN addgroup -S appgroup && adduser -S appuser -G appgroup

# Copy replxx shared libs and the app binary
COPY --from=builder /usr/local/lib/libreplxx*.so* /usr/local/lib/
COPY --from=builder /src/build/json_parser /usr/local/bin/json_parser

# Make sure dynamic linker finds libs in /usr/local/lib
ENV LD_LIBRARY_PATH=/usr/local/lib

# Working directory for mounting user data
WORKDIR /work
COPY --chown=appuser:appgroup . .
USER appuser
ENTRYPOINT ["/usr/local/bin/json_parser"]
#CMD ["/usr/local/bin/json_parser"]

#sudo docker run -it j-ql mine.json