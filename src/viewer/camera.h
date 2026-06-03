#pragma once
#include <QVector3D>
#include <QMatrix4x4>
#include <QtMath>

class Camera {
public:
    Camera();

    // View & projection matrices
    QMatrix4x4 viewMatrix() const;
    QMatrix4x4 projectionMatrix(float aspectRatio) const;

    // Controls
    void orbit(float dx, float dy);
    void pan(float dx, float dy);
    void zoom(float delta);

    // Preset views
    void fitToBox(const QVector3D& min, const QVector3D& max);
    void setFrontView();
    void setBackView();
    void setLeftView();
    void setRightView();
    void setTopView();
    void setBottomView();

    // Getters
    QVector3D position() const;
    QVector3D target() const { return m_target; }
    float distance() const { return m_distance; }
    float fov() const { return m_fov; }
    float nearPlane() const { return m_nearPlane; }
    float farPlane() const { return m_farPlane; }

    void setFov(float fov) { m_fov = fov; }

private:
    float m_distance;    // Distance from target
    float m_yaw;         // Horizontal angle in degrees
    float m_pitch;       // Vertical angle in degrees
    QVector3D m_target;  // Look-at point
    QVector3D m_up;      // Up vector

    float m_fov;
    float m_nearPlane;
    float m_farPlane;

    float m_orbitSensitivity;
    float m_panSensitivity;
    float m_zoomSensitivity;

    void clampPitch();
};
