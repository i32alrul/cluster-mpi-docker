FROM nlknguyen/alpine-mpich:onbuild

# # ------------------------------------------------------------
# # Build MPI project
# # ------------------------------------------------------------

# Put all build steps and additional package installation here

# Note: the current directory is ${WORKDIR:=/project}, which is
# also the default directory where ${USER:=mpi} will SSH login to

# Copy the content of `project` directory in the host machine to 
# the current working directory in this Docker image
COPY project/ .

# Normal build command
RUN mpicc -o mpi_hello_world mpi_hello_world.c

RUN mpicc -o send_receive send_receive.c

RUN mpicc -o ping_pong ping_pong.c

RUN mpicc -o ring ring.c

RUN mpicc -o broadcast broadcast.c

RUN mpicc -o scatter_gatter scatter_gatter.c

RUN mpicc -o mult_mat_din mult_mat_din.c

RUN mpicc -o mult_mat_est mult_mat_est.c
# ####################
# For Docker beginner:

# After Docker syntax `RUN`, you can execute any command available in 
# the current shell of the image.

# To switch to root:    USER root
# To switch back to default user: USER ${USER}
