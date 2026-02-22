namespace visual {
    class c_visual {
    public:
        bool render_players( ) {
            g_cache->update_camera( );
            //const auto& actors = g_cache->m_player_actors.load( );
            //if ( !actors )
            //    return false;

            auto list_copy = g_cache->m_player_list.get_front_buffer_copy( );
            for ( const auto& player : list_copy ) {
                //if ( !player.m_player )
                //    continue;

                //if ( !player.m_bone_array.is_valid( ) )
                //    continue;

                auto head_location = player.m_head_location;
                auto head_screen = game::project_to_screen( head_location );

                if ( g_screen->in_screen( head_screen ) ) {
                    game::f_vector2d box_min( DBL_MAX, DBL_MAX );
                    game::f_vector2d box_max( DBL_MIN, DBL_MIN );

                    for ( auto bone_pos : player.m_bound_bones ) {
                        auto screen_pos = game::project_to_screen( bone_pos );

                        if ( !screen_pos.is_valid( ) )
                            continue;

                        box_min.x = min( box_min.x, screen_pos.x );
                        box_min.y = min( box_min.y, screen_pos.y );
                        box_max.x = max( box_max.x, screen_pos.x );
                        box_max.y = max( box_max.y, screen_pos.y );
                    }

                    // Validate bounds
                    if ( box_min.x >= box_max.x || box_min.y >= box_max.y )
                        continue;

                    // Add padding
                    const float padding = 5.0f;
                    box_min.x -= padding;
                    box_min.y -= padding;
                    box_max.x += padding;
                    box_max.y += padding;

                    ImVec2 tl( box_min.x, box_min.y );
                    ImVec2 br( box_max.x, box_max.y );

                    ImGui::GetBackgroundDrawList( )->AddRect(
                        tl,
                        br,
                        ImColor( 0xA9, 0x00, 0x00, 0xFF ),
                        0.0f, 0,
                        1.5f
                    );
                }
            }

            return true;
        }
    };
}