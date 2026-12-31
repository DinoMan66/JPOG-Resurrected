// ATerrainSelection: the triangles of the squares that show the selected blocks.
#include "ATerrainSelection.h"
#include "TSysShader.h"

// Every square has 3 x 3 vertices and becomes two strips, joined by triangles without an area
void ATerrainSelection::UnlockUISquareMesh(Toshi::TSysMesh* mesh, unsigned short* indices, int numVertices, int numSquares)
{
    int numIndices = 0;
    for (int square = 0; square < numSquares; square++)
    {
        int row = square * 9;
        for (unsigned int strip = 0; strip < 2; strip++)
        {
            indices[numIndices++] = row;
            indices[numIndices++] = row;
            indices[numIndices++] = row + 3;
            indices[numIndices++] = row + 1;
            indices[numIndices++] = row + 4;
            indices[numIndices++] = row + 2;
            indices[numIndices++] = row + 5;
            indices[numIndices++] = row + 5;
            row += 3;
        }
    }
    mesh->Unlock(numVertices, numIndices);
    mesh->Validate();
    mesh->Render();
}
