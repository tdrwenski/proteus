###############################################################################
# Tutorial Dockerfile
#
# Runs openvscode-server (browser-based VSCode) under supervisord so
# tutorial participants can work through exercises in their browser.
###############################################################################

FROM ghcr.io/llnl/radiuss:clang-19-ubuntu-24.04

ARG USER=tutorial
ARG OPENVSCODE_VERSION=v1.109.5
ENV HOME=/home/${USER}

# supervisord runs openvscode-server in the foreground
RUN sudo apt-get update \
 && sudo apt-get install -y --no-install-recommends supervisor \
 && sudo rm -rf /var/lib/apt/lists/*

# Create non-root user with a fixed UID/GID so bind-mounted host dirs
# get predictable ownership. Ubuntu 24.04 ships a default `ubuntu` user
# at UID 1000, so remove it first to free the slot.
RUN sudo userdel --remove ubuntu 2>/dev/null || true \
 && sudo useradd --create-home --shell /bin/bash --uid 1000 ${USER}

# Install openvscode-server. The stable symlink at /opt/openvscode-server
# means supervisord.conf doesn't need to know the exact version.
WORKDIR /opt/archives
RUN sudo curl -fL \
        "https://github.com/gitpod-io/openvscode-server/releases/download/openvscode-server-${OPENVSCODE_VERSION}/openvscode-server-${OPENVSCODE_VERSION}-linux-x64.tar.gz" \
        -o "openvscode-server-${OPENVSCODE_VERSION}-linux-x64.tar.gz" \
 && sudo tar xzf "openvscode-server-${OPENVSCODE_VERSION}-linux-x64.tar.gz" \
 && sudo chown -R ${USER}:${USER} "openvscode-server-${OPENVSCODE_VERSION}-linux-x64" \
 && sudo ln -s "/opt/archives/openvscode-server-${OPENVSCODE_VERSION}-linux-x64" /opt/openvscode-server

USER ${USER}

# Copy the project into the user's home
COPY --chown=${USER}:${USER} . ${HOME}/tutorial/

# --- Project build section ---------------------------------------------------
USER root
RUN apt-get update \
 && apt-get install -y --no-install-recommends \
      llvm-19-dev libclang-19-dev libpolly-19-dev libzstd-dev \
 && rm -rf /var/lib/apt/lists/*
USER ${USER}

ENV LLVM_INSTALL_DIR=/usr/lib/llvm-19
ENV PROTEUS_INSTALL_DIR=${HOME}/proteus-install

WORKDIR ${HOME}/tutorial
RUN mkdir -p build \
 && cd build \
 && cmake .. \
      -DCMAKE_BUILD_TYPE=RelWithDebInfo \
      -DLLVM_INSTALL_DIR=${LLVM_INSTALL_DIR} \
      -DCMAKE_C_COMPILER=clang-19 \
      -DCMAKE_CXX_COMPILER=clang++-19 \
      -DCMAKE_INSTALL_PREFIX=${PROTEUS_INSTALL_DIR} \
 && make -j"$(nproc)" \
 && make install
# --- End project build section -----------------------------------------------

USER root
ADD ./containers/tutorial/supervisord.conf /etc/supervisord.conf
RUN sed -i "s/XXX/${USER}/g" /etc/supervisord.conf

RUN touch /var/log/openvscode-server.log \
 && chown -R ${USER}:${USER} /var/log/openvscode-server.log

EXPOSE 3000

CMD ["/usr/bin/supervisord"]
