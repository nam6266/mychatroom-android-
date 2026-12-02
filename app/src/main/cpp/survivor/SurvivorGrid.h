#ifndef MY_CHATROOM_SURVIVORGRID_H
#define MY_CHATROOM_SURVIVORGRID_H

#include <algorithm>
#include <cmath>
#include <vector>

class SurvivorGrid {
public:
    void configure(float cellSize, float coverRadius, std::size_t maxItems) {
        m_cellSize = std::max(1.0F, cellSize);
        m_side = std::max(1, static_cast<int>(std::ceil(2.0F * coverRadius / m_cellSize)));
        const std::size_t cells = at(m_side) * at(m_side);
        m_cellStart.assign(cells + 1U, 0);
        m_cursor.assign(cells, 0);
        m_entries.assign(maxItems, 0);
        m_cellOf.assign(maxItems, -1);
        m_count = 0;
    }

    template <class GetPos>
    void build(int count, float centerX, float centerY, GetPos &&getPos) {
        const float halfWidth = 0.5F * static_cast<float>(m_side) * m_cellSize;
        m_originX = centerX - halfWidth;
        m_originY = centerY - halfWidth;
        std::fill(m_cellStart.begin(), m_cellStart.end(), 0);

        for (int i = 0; i < count; ++i) {
            float x = 0.0F;
            float y = 0.0F;
            if (!getPos(i, x, y)) {
                m_cellOf[at(i)] = -1;
                continue;
            }
            const int cell = row(y) * m_side + col(x);
            m_cellOf[at(i)] = cell;
            ++m_cellStart[at(cell + 1)];
        }
        for (std::size_t c = 1; c < m_cellStart.size(); ++c) {
            m_cellStart[c] += m_cellStart[c - 1];
        }

        std::copy(m_cellStart.begin(), m_cellStart.end() - 1, m_cursor.begin());
        for (int i = 0; i < count; ++i) {
            const int cell = m_cellOf[at(i)];
            if (cell >= 0) {
                const int slot = m_cursor[at(cell)]++;
                m_entries[at(slot)] = i;
            }
        }
        m_count = count;
    }

    template <class Visit>
    void forEachCandidate(float x, float y, float radius, Visit &&visit) const {
        if (m_count == 0) {
            return;
        }
        const int c0 = col(x - radius);
        const int c1 = col(x + radius);
        const int r0 = row(y - radius);
        const int r1 = row(y + radius);
        for (int r = r0; r <= r1; ++r) {
            for (int c = c0; c <= c1; ++c) {
                const int cell = r * m_side + c;
                for (int k = m_cellStart[at(cell)]; k < m_cellStart[at(cell + 1)]; ++k) {
                    if (!visit(m_entries[at(k)])) {
                        return;
                    }
                }
            }
        }
    }

    int cellsPerSide() const { return m_side; }
    float cellSize() const { return m_cellSize; }

private:
    static std::size_t at(int i) { return static_cast<std::size_t>(i); }

    int col(float x) const {
        return std::clamp(static_cast<int>(std::floor((x - m_originX) / m_cellSize)), 0, m_side - 1);
    }
    int row(float y) const {
        return std::clamp(static_cast<int>(std::floor((y - m_originY) / m_cellSize)), 0, m_side - 1);
    }

    float m_cellSize = 1.0F;
    float m_originX = 0.0F, m_originY = 0.0F;
    int m_side = 1;
    int m_count = 0;
    std::vector<int> m_cellStart, m_cursor, m_entries, m_cellOf;
};

#endif
