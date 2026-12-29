# Participant image for Hands-on 2.2: X-HEEP tools + MATCH (TVM prebuilt). amd64 only.
# Build it with `make docker-build` (passes MATCH_REV). The repo is not in the image: it is mounted
# at /workspace/heepmatch, and participants build the Verilator model themselves (X-HEEP part of
# the tutorial): docker run -it --rm -v "$PWD":/workspace/heepmatch heepmatch:dev
#
# Kept small by:
#   - dropping the CORE-V GCC of the official X-HEEP image (~1.9 GB of its ~4.1 GB compressed):
#     we compile with riscv32-unknown-elf GCC. The rest is flattened into one layer (FROM scratch),
#     because a plain `RUN rm` on top of the official image would not make it smaller;
#   - building MATCH/TVM in a throwaway stage and copying only what runs (no TVM sources, objects,
#     git history, build tools or pip cache).

# Official X-HEEP image matching the vendored X-HEEP (ba927f1 = v1.0.7 + one CI-only commit)
ARG XHEEP_IMAGE=ghcr.io/x-heep/x-heep/x-heep-toolchain:v1.0.7@sha256:c4178202cbaf8b57911fe3edd9b1a404dbf1972ebd10cb2c96d927f4bbceb3b0

# ---- 1. MATCH: Python 3.10 + venv + TVM, all under /opt/match -------------------------------------
FROM ${XHEEP_IMAGE} AS match
ARG MATCH_REV
RUN test -n "${MATCH_REV}" || { echo "MATCH_REV not set: build with make docker-build"; exit 1; }
RUN apt-get update && apt-get install -y --no-install-recommends cmake llvm-14-dev libedit-dev libncurses-dev
# MATCH fails on Python 3.11 (Debian 12's): a conda prefix of its own, not the x-heep env
RUN /opt/conda/bin/conda create -y -p /opt/match/python python=3.10.16 && /opt/conda/bin/conda clean -afy
RUN git clone https://github.com/eml-eda/match.git /build/third_party/match && \
    git -C /build/third_party/match checkout -q "${MATCH_REV}" && \
    git -C /build/third_party/match submodule update --init --recursive
COPY scripts/build_match.sh scripts/match-requirements-extra.txt /build/scripts/
RUN PYTHON=/opt/match/python/bin/python3.10 MATCH_VENV=/opt/match/venv /build/scripts/build_match.sh
# Runtime files only: MATCH + ZigZag sources, TVM python package, the headers MATCH compiles the
# host library with, and TVM's build dir (shared libs + standalone_crt) without CMake objects
RUN cd /build/third_party/match && mkdir -p /opt/match/src && \
    cp -a match zigzag /opt/match/src/ && rm -rf /opt/match/src/zigzag/.git && \
    cp -a --parents match-tvm/python match-tvm/include match-tvm/3rdparty/dlpack/include \
        match-tvm/3rdparty/dmlc-core/include match-tvm/build /opt/match/src/ && \
    find /opt/match/src/match-tvm/build \( -name CMakeFiles -prune -o -name '*.o' \) -exec rm -rf {} + && \
    strip --strip-unneeded /opt/match/src/match-tvm/build/*.so

# ---- 2. X-HEEP tools without the CORE-V GCC -------------------------------------------------------
FROM ${XHEEP_IMAGE} AS xheep
RUN find /tools/riscv -name 'riscv32-corev-elf*' -prune -exec rm -rf {} + && \
    test -x /tools/riscv/bin/riscv32-unknown-elf-gcc

# ---- 3. Participant image -------------------------------------------------------------------------
FROM scratch
COPY --from=xheep / /
# Config of the official image (v1.0.7), lost by FROM scratch
ENV PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin \
    RISCV_XHEEP=/tools/riscv \
    VERILATOR_VERSION=v5.040 \
    VERIBLE_VERSION=v0.0-4023-gc1271a00 \
    DEBIAN_FRONTEND=noninteractive \
    TOOL_PATH=/tools/verible/verible-v0.0-4023-gc1271a00/bin:/tools/verilator/v5.040/bin:/tools/riscv/bin
SHELL ["/bin/bash", "-c"]

# Host clang: MATCH's graph flow compiles a host library with it. libllvm14: TVM's LLVM.
# unzip: MATCH unpacks tvm_runtime.zip with it (and fails silently without it).
RUN apt-get update && apt-get install -y --no-install-recommends clang libllvm14 unzip && \
    rm -rf /var/lib/apt/lists/*

COPY --from=match /opt/match /opt/match
# MATCH calls plain "clang"; X-HEEP's RISC-V clang (/tools/riscv/bin, first on PATH) has no host
# target ("unknown target triple"). The MATCH venv comes first on PATH in scripts/match_env.sh.
RUN ln -s /usr/bin/clang /opt/match/venv/bin/clang
ENV MATCH_VENV=/opt/match/venv \
    MATCH_DIR=/opt/match/src \
    COMPILER_PREFIX=riscv32-unknown-

# Non-root user `heep` (UID 1000): the dev container's remoteUser (VS Code remaps its UID/GID to
# the host user's on Linux, so files written into the mounted repo stay the user's), and the name
# `make docker-run` shows for UID 1000. git: the mounted repo belongs to the host user, not to the
# container user, so trust every folder system-wide (the official image only did it for root).
RUN useradd -m -u 1000 -U -s /bin/bash heep && git config --system --add safe.directory '*'

WORKDIR /workspace/heepmatch

ENTRYPOINT ["/usr/local/bin/entrypoint.sh"]
CMD ["/bin/bash", "-l"]
