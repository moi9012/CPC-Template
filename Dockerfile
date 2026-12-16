FROM gcc:14

WORKDIR /workspace
COPY source/ /workspace/

CMD ["bash"]
