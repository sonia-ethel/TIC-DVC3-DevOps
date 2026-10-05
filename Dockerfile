FROM debian:10

# Debian 10 n'est plus maintenue : ses paquets ont ete deplaces sur archive.debian.org
RUN echo "deb http://archive.debian.org/debian buster main" > /etc/apt/sources.list \
    && echo "deb http://archive.debian.org/debian-security buster/updates main" >> /etc/apt/sources.list \
    && rm -f /etc/dpkg/dpkg.cfg.d/docker \
    && apt-get -o Acquire::Check-Valid-Until=false update \
    && apt-get install -y --no-install-recommends \
       gcc make libc6-dev man-db manpages manpages-dev less valgrind \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /myls
