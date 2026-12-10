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
  int suma, dato;
  // Cada proceso dispone de un dato cualquiera.
  dato = numProcs − miId + 1;
  printf( "Proc %d Dato vale: %d \n", miId, dato );
 
  // ... Incluir codigo asociado a los ejercicios 1 y 2
  MPI_Reduce( &dato, &suma, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD );

    if ( miId == 0 ) {
      printf( "Proc %d Suma final: %d \n", miId, suma );
    }
  // --------------------------------------------------------------------------

  // Finalizacion de MPI.
  MPI_Finalize();

  // Fin de programa.
  printf( "Final de programa (%d) \n", miId );
  return 0;
}

