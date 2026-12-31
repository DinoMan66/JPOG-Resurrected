// ATreeDistribution: reading the trees from their file. Apart from the functions it calls out of line.
#include "ATreeDistribution.h"
#include "TFile.h"
#include "TNewDelete.h"

bool ATreeDistribution::Create(Toshi::TCString fileName)
{
    Toshi::TFile* file = Toshi::TFile::Create(fileName, 1);
    if (file == 0)
    {
        fileName.Print();
        return false;
    }
    file->Seek(0, Toshi::TFile::TSEEK_END);
    int size = file->Tell();
    file->Seek(0, Toshi::TFile::TSEEK_SET);
    char* text = new char[size + 1];
    m_pText = text;
    int length = file->Read(text, size);
    Toshi::TFile::Destroy(file);
    text[length] = 0;

    IniFileVariable variable;
    SkipLine();
    GetVariable(variable);
    m_usNumType1Points = variable.m_sInt;
    GetVariable(variable);
    m_usNumType2Points = variable.m_sInt;
    GetVariable(variable);
    m_pfUnk10 = new float[variable.m_sInt];
    m_pType1Points = new AType1Trees[m_usNumType1Points];
    m_pType2Points = new AType2Trees[m_usNumType2Points];

    int firstValue = 0;
    int tree = 0;               // the file counts the trees of both types in one row
    for (int i = 0; i < m_usNumType1Points; i++)
    {
        SkipLine();
        SkipLine();
        SkipLine();
        GetVariable(variable);
        m_pType1Points[tree].m_fX = variable.m_fX;
        m_pType1Points[tree].m_fZ = variable.m_fY;
        GetVariable(variable);
        m_pType1Points[tree].m_unk08 = variable.m_sInt;
        m_pType1Points[tree].m_pusUnk10 = new unsigned short[variable.m_sInt];
        for (int j = 0; j < m_pType1Points[tree].m_unk08; j++)
        {
            GetVariable(variable);
            m_pType1Points[tree].m_pusUnk10[j] = variable.m_sInt;
        }
        m_pType1Points[tree].m_pfUnk0C = &m_pfUnk10[firstValue];
        for (int k = 0; k < m_pType1Points[tree].m_unk08; k++)
        {
            GetVariable(variable);
            m_pType1Points[tree].m_pfUnk0C[k] = variable.m_fFloat;
        }
        firstValue += m_pType1Points[tree].m_unk08;
        tree++;
    }
    for (int m = 0; m < m_usNumType2Points; m++)
    {
        GetVariable(variable);
        m_pType2Points[tree - m_usNumType1Points].m_unk08 = variable.m_fFloat;
        SkipLine();
        SkipLine();
        m_pType2Points[tree - m_usNumType1Points].m_usNumber = tree;
        GetVariable(variable);
        m_pType2Points[tree - m_usNumType1Points].m_fX = variable.m_fX;
        m_pType2Points[tree - m_usNumType1Points].m_fZ = variable.m_fY;
        SkipLine();
        tree++;
    }
    delete[] text;
    SectionSortBothTypes(8, 128, 128);
    return true;
}
