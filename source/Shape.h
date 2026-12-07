#ifndef SHAPE
#define SHAPE

#include "framework.h"

namespace Geometry
{
    struct Shape
    {
    protected:
        Color m_Color = WHITE;
    
    public:
        Shape(Color color) : m_Color(color) { ; }
        virtual ~Shape() = default;

        virtual void Draw(Vector2& position) const = 0;
        virtual void Draw(Vector2& position, float& rotation) const = 0;

        void SetColor(Color color) { m_Color = color; }
    };

    struct Circle : public Shape
    {
    private:
        float m_Radius = 1.f;

    public:
        Circle(float radius, Color color) : Shape(color), m_Radius(radius) { ; }
        void Draw(Vector2& position) const override                   { DrawCircle(position.x, position.y, m_Radius, m_Color); }
        void Draw(Vector2& position, float& rotation) const override  { DrawCircle(position.x, position.y, m_Radius, m_Color); }
    };

    // struct Ellipse : public Shape
    // {
    // private:
    //     Vector2 m_Radius = { 1, 2 };
    //
    // public:
    //     Ellipse(Vector2 radius, Color color) : Shape(color), m_Radius(radius) { ; }
    //     void Draw(Vector2& position) override { DrawEllipse(position.x, position.y, m_Radius.x, m_Radius.y, m_Color); }
    //     void Draw(Vector2& position, float& rotation) override  { DrawEllipse(position.x, position.y, m_Radius.x, m_Radius.y, m_Color); }
    // };

    struct Rectangle : public Shape
    {
    private:
        Vector2 m_Size = { 2, 1 };

    public:
        Rectangle(Vector2 size, Color color) : Shape(color), m_Size(size) { ; }
        void Draw(Vector2& position) const override { DrawRectangle(position.x - m_Size.x * 0.5f, position.y - m_Size.y * 0.5f, m_Size.x, m_Size.y, m_Color); }
        void Draw(Vector2& position, float& rotation) const override;
    };

    struct Triangle : public Shape
    {
    private:
        Vector2 m_V1 = { 2, 1 };
        Vector2 m_V2 = { 2, 1 };
        Vector2 m_V3 = { 2, 1 };

    public:
        Triangle(Vector2 v1, Vector2 v2, Vector2 v3, Color color);
        void Draw(Vector2& position) const override { DrawTriangle(m_V1 + position, m_V2 + position, m_V3 + position, m_Color); }
        void Draw(Vector2& position, float& rotation) const override;
    };
}

#endif