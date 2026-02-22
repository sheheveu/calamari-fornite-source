#pragma once

namespace game {
    f_matrix to_rotation_matrix( f_rotator& rotation ) {
        f_matrix matrix = {};

        auto rad_pitch = ( rotation.pitch * std::numbers::pi / 180.f );
        auto rad_yaw = ( rotation.yaw * std::numbers::pi / 180.f );
        auto rad_roll = ( rotation.roll * std::numbers::pi / 180.f );

        auto sin_pitch = sin( rad_pitch );
        auto cos_pitch = cos( rad_pitch );

        auto sin_yaw = sin( rad_yaw );
        auto cos_yaw = cos( rad_yaw );

        auto sin_roll = sin( rad_roll );
        auto cos_roll = cos( rad_roll );

        matrix.x_plane.x = cos_pitch * cos_yaw;
        matrix.x_plane.y = cos_pitch * sin_yaw;
        matrix.x_plane.z = sin_pitch;
        matrix.x_plane.w = 0.f;

        matrix.y_plane.x = sin_roll * sin_pitch * cos_yaw - cos_roll * sin_yaw;
        matrix.y_plane.y = sin_roll * sin_pitch * sin_yaw + cos_roll * cos_yaw;
        matrix.y_plane.z = -sin_roll * cos_pitch;
        matrix.y_plane.w = 0.f;

        matrix.z_plane.x = -( cos_roll * sin_pitch * cos_yaw + sin_roll * sin_yaw );
        matrix.z_plane.y = cos_yaw * sin_roll - cos_roll * sin_pitch * sin_yaw;
        matrix.z_plane.z = cos_roll * cos_pitch;
        matrix.z_plane.w = 0.f;

        matrix.w_plane.w = 1.f;
        return matrix;
    }

    f_vector2d project_to_screen( f_vector& world_location ) {
        auto matrix = to_rotation_matrix( cache::m_camera->m_rotation );

        auto axis_x = f_vector( matrix.x_plane.x, matrix.x_plane.y, matrix.x_plane.z );
        auto axis_y = f_vector( matrix.y_plane.x, matrix.y_plane.y, matrix.y_plane.z );
        auto axis_z = f_vector( matrix.z_plane.x, matrix.z_plane.y, matrix.z_plane.z );

        auto delta = (
            world_location - cache::m_camera->m_location
            );

        auto transform = f_vector(
            delta.vector_scalar( axis_y ),
            delta.vector_scalar( axis_z ),
            delta.vector_scalar( axis_x )
        );

        transform.z = ( transform.z < 1.f ) ? 1.f : transform.z;

        auto fov_radians = tan( cache::m_camera->m_field_of_view * std::numbers::pi / 360.f );
        return f_vector2d(
            g_screen->m_width_center + transform.x * ( g_screen->m_width_center / fov_radians ) / transform.z,
            g_screen->m_height_center - transform.y * ( g_screen->m_width_center / fov_radians ) / transform.z
        );
    }
}