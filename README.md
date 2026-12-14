# Clúster MPI con Docker

Práctica de Arquitecturas Paralelas: un clúster de nodos MPICH en contenedores para ejecutar y medir programas paralelos.

## Programas (`cluster/project/`)

- `mult_mat_est.c` y `mult_mat_din.c`: multiplicación de matrices con reparto estático y dinámico
- `scatter_gatter.c`, `broadcast.c`, `ring.c`, `ping_pong.c`, `send_receive.c`: patrones de comunicación
- `mpi_hello_world.c`: comprobación del clúster

## Puesta en marcha

```
cd cluster
./cluster.sh up
```

Las claves SSH de los nodos no se incluyen: `cluster.sh` las genera en `cluster/ssh/` si no existen. Más opciones en [cluster/README.md](cluster/README.md).

## Créditos

Basado en [alpine-mpich](https://github.com/NLKNguyen/alpine-mpich) (licencia MIT, ver `LICENSE`), a partir de un repositorio inicial de Alejandro Gómez Amaro.
