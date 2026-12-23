#pragma once


#include "glm/glm.hpp"
#include "glm/gtc/quaternion.hpp"


class OrbitCamera
{
public:
    OrbitCamera(const glm::vec3& base_position,
                float initial_pitch,
                float initial_yaw,
                float initial_roll);

    void orbit(float yaw_delta,
               float pitch_delta);

    void roll(float roll_delta);
    void zoom(float distance_delta);

    glm::vec3 get_position() const;
    glm::mat4 get_view_matrix() const;

private:
    void rotate_local(const glm::quat& rotation);

private:
    float m_distance;

    glm::vec3 m_position;
    glm::quat m_orbit_orientation;
};