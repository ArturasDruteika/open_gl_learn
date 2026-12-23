#include "camera_orbit.hpp"

#include "glm/gtc/matrix_transform.hpp"

#include <algorithm>


namespace
{
    constexpr float MIN_CAMERA_DISTANCE = 0.5f;
    constexpr float MAX_CAMERA_DISTANCE = 10.0f;
}


OrbitCamera::OrbitCamera(const glm::vec3& base_position,
                         float initial_pitch,
                         float initial_yaw,
                         float initial_roll)
    : m_distance{ glm::length(base_position) }
    , m_position{ base_position }
    , m_orbit_orientation{ 1.0f, 0.0f, 0.0f, 0.0f }
{
    orbit(initial_yaw, initial_pitch);
    roll(initial_roll);
}

void OrbitCamera::orbit(float yaw_delta,
                        float pitch_delta)
{
    // Yaw
    if (yaw_delta != 0.0f)
    {
        const glm::quat yaw_rotation = glm::angleAxis(-yaw_delta,
                                                      glm::vec3(0.0f, 1.0f, 0.0f));

        rotate_local(yaw_rotation);
    }

    // Pitch
    if (pitch_delta != 0.0f)
    {
        const glm::quat pitch_rotation = glm::angleAxis(-pitch_delta,
                                                        glm::vec3(1.0f, 0.0f, 0.0f));

        rotate_local(pitch_rotation);
    }
}

void OrbitCamera::roll(float roll_delta)
{
    if (roll_delta == 0.0f)
        return;

    const glm::quat roll_rotation = glm::angleAxis(roll_delta,
                                                   glm::vec3(0.0f, 0.0f, -1.0f));

    rotate_local(roll_rotation);
}

void OrbitCamera::zoom(float distance_delta)
{
    const float new_distance = std::clamp(m_distance + distance_delta,
                                          MIN_CAMERA_DISTANCE,
                                          MAX_CAMERA_DISTANCE);

    m_position *= new_distance / m_distance;
    m_distance = new_distance;
}

glm::vec3 OrbitCamera::get_position() const
{
    return m_position;
}

glm::mat4 OrbitCamera::get_view_matrix() const
{
    const glm::vec3 camera_up = m_orbit_orientation * glm::vec3(0.0f, 1.0f, 0.0f);

    return glm::lookAtLH(m_position,
                         glm::vec3(0.0f, 0.0f, 0.0f),
                         camera_up);
}

void OrbitCamera::rotate_local(const glm::quat& rotation)
{
    const glm::quat previous_orientation = m_orbit_orientation;

    m_orbit_orientation = glm::normalize(m_orbit_orientation * rotation);

    m_position = (m_orbit_orientation * glm::conjugate(previous_orientation)) * m_position;
}