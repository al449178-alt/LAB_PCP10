#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

// ============================================================================
int main( int argc, char * argv[] ) {
  int  numProcs, miId;

  // Inicializa MPI.
  MPI_Init( &argc, &argv );
  MPI_Comm_size( MPI_COMM_WORLD, &numProcs );
  MPI_Comm_rank( MPI_COMM_WORLD, &miId );

  // --------------------------------------------------------------------------
  int prc, suma, aux, dato, ultimoPar;
  MPI_Status st ;
  // Cada proceso dispone de un dato cualquiera.
  dato = numProcs - miId + 1;
  printf( "Proc %d Dato vale: %d \n", miId, dato );

  // ... Incluir codigo asociado a los ejercicios 1 y 2
  ultimoPar = numProcs - 1;

  if ( ultimoPar % 2 != 0 ) {
      ultimoPar--;
    }

  if ( miId == 0 ) {
      suma = dato;
      if ( ultimoPar >= 2 ) {
        MPI_Recv( &aux, 1, MPI_INT, 2, 33, MPI_COMM_WORLD, &st );
        suma += aux;
      }
      printf( "Proc %d Suma final: %d \n", miId, suma );
    } else if ( miId % 2 == 0 ) {
      if ( miId < ultimoPar ) {
        MPI_Recv( &aux, 1, MPI_INT, miId + 2, 33, MPI_COMM_WORLD, &st );
        dato += aux;
      }
      MPI_Send( &dato, 1, MPI_INT, miId - 2, 33, MPI_COMM_WORLD );
    }
  // --------------------------------------------------------------------------

  // Finalizacion de MPI.
  MPI_Finalize();

  // Fin de programa.
  printf( "Final de programa (%d) \n", miId );
  return 0;
}