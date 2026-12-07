#include "Shape.h"

#ifdef SHAPE
#include <utility>

void Geometry::Rectangle::Draw(Vector2 &position, float &rotation) const
{
    ::Rectangle rec{ position.x + m_Position.x, position.y + m_Position.y, m_Size.x, m_Size.y };
    Vector2 origin{ m_Size.x * 0.5f, m_Size.y * 0.5f };
    DrawRectanglePro(rec, origin, rotation, m_Color);
}

Geometry::Triangle::Triangle(Vector2 v1, Vector2 v2, Vector2 v3, Vector2 position, Color color) : Shape(position, color), m_V1(v1), m_V2(v2), m_V3(v3)
{
    if((m_V2.x - m_V1.x) * (m_V3.y - m_V1.y) - (m_V2.y - m_V1.y) * (m_V3.x - m_V1.x) > 0)
        std::swap(m_V2, m_V3);
}

void Geometry::Triangle::Draw(Vector2 &position, float &rotation) const
{
    Vector2 movedV1 = Vector2Add(Vector2Rotate(m_V1 + m_Position, rotation), position * DEG2RAD);
    Vector2 movedV2 = Vector2Add(Vector2Rotate(m_V2 + m_Position, rotation), position * DEG2RAD);
    Vector2 movedV3 = Vector2Add(Vector2Rotate(m_V3 + m_Position, rotation), position * DEG2RAD);
        
    DrawTriangle(movedV1, movedV2, movedV3, m_Color);
}

#endif