#include "Shape.h"

#ifdef SHAPE
#include <utility>

// SHAPE
void Geometry::Shape::PushTriangle(AVector<Vertex> &out, Vector2 a, Vector2 b, Vector2 c) const
{
    if((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x) > 0)
        std::swap(b, c);

    out.Push_Back({ a, m_Color });
    out.Push_Back({ b, m_Color });
    out.Push_Back({ c, m_Color });
}

// RECTANGLE
size_t Geometry::Rectangle::PushTriangles(AVector<Vertex> &out) const
{
    Vector2 half{ m_Size.x * 0.5f, m_Size.y * 0.5f };
    Vector2 vertices[4] = { { -half.x, -half.y }, { half.x, -half.y }, { half.x, half.y }, { -half.x, half.y } };

    for(size_t i = 0; i < 4; i++)
        vertices[i] = Vector2Add(m_Position, Vector2Rotate(vertices[i], m_Rotation));

    PushTriangle(out,
        vertices[0],
        vertices[1],
        vertices[2]
    );
    PushTriangle(out,
        vertices[0],
        vertices[2],
        vertices[3]
    );
    return 2;
}

// TRIANGLE
Geometry::Triangle::Triangle(Vector2 v1, Vector2 v2, Vector2 v3, Color color, Vector2 position, float rotation) : Shape(color, position, rotation), m_V1(v1), m_V2(v2), m_V3(v3)
{
    if((m_V2.x - m_V1.x) * (m_V3.y - m_V1.y) - (m_V2.y - m_V1.y) * (m_V3.x - m_V1.x) > 0)
        std::swap(m_V2, m_V3);
}

size_t Geometry::Triangle::PushTriangles(AVector<Vertex> &out) const
{
    Vector2 vertices[3] = { m_V1, m_V2, m_V3 };

    for(size_t i = 0; i < 3; i++)
        vertices[i] = Vector2Add(m_Position, Vector2Rotate(vertices[i], m_Rotation));

    PushTriangle(out,
        vertices[0],
        vertices[1],
        vertices[2]
    );
    return 1;
}

#endif