#ifndef SHAPE
#define SHAPE

#include "framework.h"
#include "AVector.h"

namespace Geometry
{
    struct Vertex
    {
        Vector2 pos;
        Color col;
    };

    struct Shape
    {
    protected:
        Color m_Color;
        Vector2 m_Position;
        float m_Rotation;
    
    protected:
        void PushTriangle(AVector<Vertex>& out, Vector2 a, Vector2 b, Vector2 c) const;
    
    public:
        Shape(Color color, Vector2 position, float rotation) : m_Color(color), m_Position(position), m_Rotation(rotation) { ; }
        virtual ~Shape() = default;

        virtual size_t PushTriangles(AVector<Vertex>& out) const = 0;
    };

    // struct Circle : public Shape
    // {
    // private:
    //     float m_Radius = 1.f;
    //
    // public:
    //     Circle(float radius, Color color, Vector2 position, float rotation) : Shape(color, position, rotation), m_Radius(radius) { ; }
    //     void Draw() const override                   { DrawCircle(m_Position.x, m_Position.y, m_Radius, m_Color); }
    // };

    struct Rectangle : public Shape
    {
    private:
        Vector2 m_Size = { 2, 1 };

    public:
        Rectangle(Vector2 size, Color color, Vector2 position, float rotation) : Shape(color, position, rotation), m_Size(size) { ; }
        
        size_t PushTriangles(AVector<Vertex>& out) const override;
    };

    struct Triangle : public Shape
    {
    private:
        Vector2 m_V1 = { 2, 1 };
        Vector2 m_V2 = { 2, 1 };
        Vector2 m_V3 = { 2, 1 };

    public:
        Triangle(Vector2 v1, Vector2 v2, Vector2 v3, Color color, Vector2 position, float rotation);
        size_t PushTriangles(AVector<Vertex>& out) const override;
    };
}

#endif