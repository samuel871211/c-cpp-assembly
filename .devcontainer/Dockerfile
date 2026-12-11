FROM --platform=linux/amd64 ubuntu:26.04

# 安裝過程中不要跳出互動式選單，一律直接套用預設值
ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    gdb \
    python3 \
    python3-pip \
    python3-venv \
    file \
    git \
    curl \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*
