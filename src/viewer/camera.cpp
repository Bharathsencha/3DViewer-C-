#include "camera.h"

Camera::Camera()
    : m_distance(5.0f)
    , m_yaw(45.0f)
    , m_pitch(30.0f)
    , m_target(0.0f, 0.0f, 0.0f)
    , m_up(0.0f, 1.0f, 0.0f)
    , m_fov(45.0f)
    , m_nearPlane(0.01f)
    , m_farPlane(10000.0f)
    , m_orbitSensitivity(0.3f)
    , m_panSensitivity(0.003f)
    , m_zoomSensitivity(0.1f)
{
}

QVector3D Camera::position() const {
    float yawRad = qDegreesToRadians(m_yaw);
    float pitchRad = qDegreesToRadians(m_pitch);

    float x = m_distance * cosf(pitchRad) * sinf(yawRad);
    float y = m_distance * sinf(pitchRad);
    float z = m_distance * cosf(pitchRad) * cosf(yawRad);

    return m_target + QVector3D(x, y, z);
}

QMatrix4x4 Camera::viewMatrix() const {
    QMatrix4x4 view;
    view.lookAt(position(), m_target, m_up);
    return view;
}

QMatrix4x4 Camera::projectionMatrix(float aspectRatio) const {
    QMatrix4x4 proj;
    proj.perspective(m_fov, aspectRatio, m_nearPlane, m_farPlane);
    return proj;
}

void Camera::orbit(float dx, float dy) {
    m_yaw -= dx * m_orbitSensitivity;
    m_pitch += dy * m_orbitSensitivity;
    clampPitch();
}

void Camera::pan(float dx, float dy) {
    QVector3D forward = (m_target - position()).normalized();
    QVector3D right = QVector3D::crossProduct(forward, m_up).normalized();
    QVector3D up = QVector3D::crossProduct(right, forward).normalized();

    float panScale = m_distance * m_panSensitivity;
    QVector3D offset = right * (-dx * panScale) + up * (dy * panScale);

    m_target += offset;
}

void Camera::zoom(float delta) {
    m_distance *= (1.0f - delta * m_zoomSensitivity);
    m_distance = qMax(0.01f, qMin(m_distance, 50000.0f));
}

void Camera::fitToBox(const QVector3D& min, const QVector3D& max) {
    QVector3D center = (min + max) * 0.5f;
    float diagonal = (max - min).length();

    m_target = center;
    m_distance = diagonal * 1.5f;
    m_yaw = 45.0f;
    m_pitch = 25.0f;

    // Adjust near/far planes based on model size
    m_nearPlane = diagonal * 0.001f;
    m_farPlane = diagonal * 100.0f;
}

void Camera::setFrontView() {
    m_yaw = 0.0f;
    m_pitch = 0.0f;
}

void Camera::setBackView() {
    m_yaw = 180.0f;
    m_pitch = 0.0f;
}

void Camera::setLeftView() {
    m_yaw = 90.0f;
    m_pitch = 0.0f;
}

void Camera::setRightView() {
    m_yaw = -90.0f;
    m_pitch = 0.0f;
}

void Camera::setTopView() {
    m_yaw = 0.0f;
    m_pitch = 89.0f;
}

void Camera::setBottomView() {
    m_yaw = 0.0f;
    m_pitch = -89.0f;
}

void Camera::clampPitch() {
    if (m_pitch > 89.0f) m_pitch = 89.0f;
    if (m_pitch < -89.0f) m_pitch = -89.0f;
}
