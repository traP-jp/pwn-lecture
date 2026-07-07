FROM --platform=linux/amd64 ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
ENV LANG=C.UTF-8
ENV TZ=Asia/Tokyo

RUN dpkg --add-architecture i386 \
    && apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    gcc-multilib \
    gdb \
    libc6-dbg \
    libc6-dbg:i386 \
    checksec \
    patchelf \
    file \
    xxd \
    ltrace \
    strace \
    netcat-openbsd \
    socat \
    python3 \
    python3-pip \
    python3-dev \
    ruby \
    git \
    vim \
    curl \
    ca-certificates \
    sudo \
    && rm -rf /var/lib/apt/lists/*

RUN python3 -m pip install --no-cache-dir --upgrade pip \
    && python3 -m pip install --no-cache-dir pwntools ROPgadget

RUN gem install one_gadget --no-document

ARG USERNAME=vscode
ARG USER_UID=1000
ARG USER_GID=$USER_UID
RUN groupadd --gid $USER_GID $USERNAME \
    && useradd --uid $USER_UID --gid $USER_GID -m -s /bin/bash $USERNAME \
    && echo "$USERNAME ALL=(ALL) NOPASSWD:ALL" > /etc/sudoers.d/$USERNAME \
    && chmod 0440 /etc/sudoers.d/$USERNAME

USER $USERNAME
WORKDIR /home/$USERNAME

RUN git clone --depth 1 https://github.com/pwndbg/pwndbg ~/pwndbg \
    && cd ~/pwndbg \
    && ./setup.sh

CMD ["/bin/bash"]
