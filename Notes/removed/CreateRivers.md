# ASimJPHeightFieldGeneration::CreateRivers (SimJPTerrain 0x122F0)

Written 2026-12-30, never built. The original has TMath::RoundToInt inlined four times (`fld; fistp dword`, hand-written FPU code), which
plain C++ cannot express: deferred with TMath::RoundToInt, see Notes\DEFERRED_DECISIONS.md, A4. Reference only.

```cpp
// Chooses where the rivers run and cuts them into the land. Each goes from one edge of the map to another, away from the ends of
// the others and without crossing them; up to noOfJoins of them start at a point of an earlier river instead. A river that finds no
// place in 100 tries is left out, and its ends are 0.
void ASimJPHeightFieldGeneration::CreateRivers(unsigned int width, unsigned int height, Toshi::TVector2* starts, Toshi::TVector2* ends,
                                               int noOfRivers, int noOfJoins)
{
    Toshi::THPTimer timer;
    ASimJPRiverGeneration** rivers = new ASimJPRiverGeneration*[noOfRivers];
    int i;
    for (i = 0; i < noOfRivers; i++)
    {
        rivers[i] = 0;
    }
    int startX = 0;
    int startY = 0;
    int endX;
    int endY;
    int joins = 0;
    float maxX = width - 1;
    float maxY = height - 1;
    for (i = 0; i < noOfRivers; i++)
    {
        bool joined = false;
        int j;
        if (i > 0 && joins < noOfJoins)
        {
            int other = m_oRand.GetInt(i);
            while (!rivers[other])
            {
                other = m_oRand.GetInt(i);
            }
            float along = 0.5f * m_oRand.GetFloat() + 0.25f;
            float joinX;
            float joinY;
            rivers[other]->GetPoint((int)(along * rivers[other]->GetNoOfPoints()), joinX, joinY);
            startX = (int)joinX;
            startY = (int)joinY;
            joined = true;
        }

        bool searching = true;
        for (int tries = 0; searching == true && tries < 100; tries++)
        {
            timer.Update();
            timer.GetCurrent();
            int attempt = 0;
            float nearest;
            do
            {
                // Which edges it starts from and ends at; the first river always crosses the whole map
                int edges = m_oRand.GetInt(6);
                if (i == 0)
                {
                    edges &= 1;
                }
                if (edges == 0)
                {
                    if (!joined)
                    {
                        startX = m_oRand.GetInt(25, width - 50);
                        startY = 0;
                        endX = m_oRand.GetInt(25, width - 50);
                        endY = height - 1;
                    }
                    else
                    {
                        endX = m_oRand.GetInt(25, width - 50);
                        endY = 0;
                    }
                }
                else if (edges == 1)
                {
                    if (!joined)
                    {
                        startX = 0;
                        startY = m_oRand.GetInt(25, height - 50);
                        endX = width - 1;
                        endY = m_oRand.GetInt(25, height - 50);
                    }
                    else
                    {
                        endX = 0;
                        endY = m_oRand.GetInt(25, height - 50);
                    }
                }
                else if (edges == 2)
                {
                    if (!joined)
                    {
                        startX = 0;
                        startY = m_oRand.GetInt(25, height - 50);
                        endX = m_oRand.GetInt(25, width - 50);
                        endY = height - 1;
                    }
                    else
                    {
                        endX = width - 1;
                        endY = m_oRand.GetInt(25, height - 50);
                    }
                }
                else if (edges == 3)
                {
                    if (!joined)
                    {
                        startX = m_oRand.GetInt(25, width - 50);
                        startY = 0;
                        endX = width - 1;
                        endY = m_oRand.GetInt(25, height - 50);
                    }
                    else
                    {
                        endX = m_oRand.GetInt(25, width - 50);
                        endY = height - 1;
                    }
                }
                else if (edges == 4)
                {
                    if (!joined)
                    {
                        startX = 0;
                        startY = m_oRand.GetInt(25, height - 50);
                        endX = m_oRand.GetInt(25, width - 50);
                        endY = 0;
                    }
                    else if (m_oRand.GetInt(2) == 0)
                    {
                        endX = m_oRand.GetInt(25, width - 50);
                        endY = 0;
                    }
                    else
                    {
                        endX = 0;
                        endY = m_oRand.GetInt(25, height - 50);
                    }
                }
                else
                {
                    if (!joined)
                    {
                        startX = m_oRand.GetInt(25, width - 50);
                        startY = 0;
                        endX = 0;
                        endY = m_oRand.GetInt(25, height - 50);
                    }
                    else if (m_oRand.GetInt(2) == 0)
                    {
                        endX = width - 1;
                        endY = m_oRand.GetInt(25, height - 50);
                    }
                    else
                    {
                        endX = m_oRand.GetInt(25, width - 50);
                        endY = height - 1;
                    }
                }

                // How close the ends of the other rivers on the same edges are
                nearest = 100.0f;
                for (j = 0; j < i; j++)
                {
                    float gap;
                    if (startY == 0 && starts[j].y == 0.0f)
                    {
                        gap = startX - starts[j].x;
                        if (gap < 0.0f)
                        {
                            gap = -gap;
                        }
                        nearest = gap > nearest ? nearest : gap;
                    }
                    if (endY == (int)(height - 1) && ends[j].y == maxY)
                    {
                        gap = endX - ends[j].x;
                        if (gap < 0.0f)
                        {
                            gap = -gap;
                        }
                        nearest = gap > nearest ? nearest : gap;
                    }
                    if (startX == 0 && starts[j].x == 0.0f)
                    {
                        gap = startY - starts[j].y;
                        if (gap < 0.0f)
                        {
                            gap = -gap;
                        }
                        nearest = gap > nearest ? nearest : gap;
                    }
                    if (endX == (int)(width - 1) && ends[j].x == maxX)
                    {
                        gap = endY - ends[j].y;
                        if (gap < 0.0f)
                        {
                            gap = -gap;
                        }
                        nearest = gap > nearest ? nearest : gap;
                    }
                }
                attempt += 2;
            } while (nearest < 30.0f && attempt < 50);
            timer.Update();
            timer.GetCurrent();

            bool crosses = false;
            Toshi::TVector2 start;
            Toshi::TVector2 end;
            start.x = startX;
            start.y = startY;
            end.x = endX;
            end.y = endY;
            timer.Update();
            timer.GetCurrent();
            for (j = 0; j < i; j++)
            {
                if (rivers[j])
                {
                    Toshi::TVector2 from;
                    Toshi::TVector2 to;
                    rivers[j]->GetPoint(0, from.x, from.y);
                    for (int point = 1; point < rivers[j]->GetNoOfPoints() - 5; point += rivers[j]->GetNoOfPoints() >> 4)
                    {
                        rivers[j]->GetPoint(point, to.x, to.y);
                        Toshi::TVector2 crossing;
                        if (Toshi::TMath::LineSegmentVsLineSegment2D(start, end, from, to, crossing) == true)
                        {
                            // Where it joins the other river they may touch
                            if (fabs(crossing.x - start.x) >= 2.0f || fabs(crossing.y - start.y) >= 2.0f)
                            {
                                crosses = true;
                                break;
                            }
                        }
                        else
                        {
                            from = to;
                        }
                    }
                }
            }
            timer.Update();
            timer.GetCurrent();
            if (crosses != true)
            {
                timer.Update();
                timer.GetCurrent();
                startX = Toshi::TMath::RoundToInt(start.x);
                startY = Toshi::TMath::RoundToInt(start.y);
                endX = Toshi::TMath::RoundToInt(end.x);
                endY = Toshi::TMath::RoundToInt(end.y);
                float length = sqrt((end.x - start.x) * (end.x - start.x) + (end.y - start.y) * (end.y - start.y)) / width * 0.8f + 0.2f;
                searching = false;
                if (joined == true)
                {
                    rivers[i] = new ASimJPRiverGeneration((int)(80.0f * length), length * 56.0f, start.x, start.y, end.x, end.y, 0.0f, 0.0f,
                                                          maxX, maxY);
                }
                else
                {
                    rivers[i] = new ASimJPRiverGeneration((int)(length * 80.0f), length * 80.0f, start.x, start.y, end.x, end.y, 0.0f, 0.0f,
                                                          maxX, maxY);
                }
                timer.Update();
                timer.GetCurrent();
            }
        }

        if (rivers[i])
        {
            if (joined == true)
            {
                joins++;
            }
            timer.Update();
            timer.GetCurrent();
            ConvertToHeightField(rivers[i], true, m_sWidth / (float)width, m_sHeight / (float)height);
            starts[i].x = startX;
            starts[i].y = startY;
            ends[i].x = endX;
            ends[i].y = endY;
            timer.Update();
            timer.GetCurrent();
        }
        else
        {
            starts[i].x = 0.0f;
            starts[i].y = 0.0f;
            ends[i].x = 0.0f;
            ends[i].y = 0.0f;
        }
    }
    for (i = 0; i < noOfRivers; i++)
    {
        delete rivers[i];
    }
    delete[] rivers;
}
```
