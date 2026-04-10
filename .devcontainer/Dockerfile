FROM mcr.microsoft.com/devcontainers/cpp:1-ubuntu-22.04

# Install Node.js (v18)
RUN su vscode -c "source /usr/local/share/nvm/nvm.sh && nvm install 18 && nvm use 18"

# Install dependencies required by the backend
RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
    && apt-get -y install --no-install-recommends \
    libmysqlcppconn-dev \
    libboost-all-dev \
    mysql-client \
    curl \
    cmake \
    && apt-get clean -y && rm -rf /var/lib/apt/lists/*
