#pragma once

namespace cache {
	class c_cache {
	public:
		std::atomic<std::shared_ptr<std::unordered_map<game::c_fort_player_pawn_athena*, c_player>>> m_player_actors;
		double_buffered_cache< game::c_fort_player_pawn_athena* > m_player_cache;
		double_buffered_cache< c_player > m_player_list;
		mutex::shared_mutex m_actor_mutex;

		c_cache( ) {
			m_player_actors.store( std::make_shared<std::unordered_map<game::c_fort_player_pawn_athena*, c_player>>( ) );
		}

		void update_world( ) {
loop_start:
			if ( !this->update_pointers( ) )
				goto loop_start;

			static constexpr ch::milliseconds warmup_interval = ch::milliseconds( 15000 );
			static constexpr ch::milliseconds local_interval = ch::milliseconds( 5000 );

			ch::high_resolution_clock::time_point now = ch::high_resolution_clock::now( );

			ch::high_resolution_clock::time_point local_tick = now - local_interval;
			ch::high_resolution_clock::time_point warmup_tick = now - warmup_interval;

			std::vector<ch::milliseconds> intervals =
			{
				warmup_interval, local_interval
			};

			static ch::milliseconds lowest_interval = *std::min_element( intervals.begin( ), intervals.end( ) );

			while ( true ) {
				utility::update_function( warmup_interval, warmup_tick,
					[ & ] { update_pointers( ); }
				);

				utility::sleep_short( lowest_interval.count( ) );
			}

			goto loop_start;
		}

		void update_cache( ) {
loop_start:
			static constexpr ch::milliseconds actors_interval = ch::milliseconds( 250 );

			ch::high_resolution_clock::time_point now = ch::high_resolution_clock::now( );

			ch::high_resolution_clock::time_point actors_tick = now - actors_interval;

			std::vector<ch::milliseconds> intervals =
			{
				actors_interval
			};

			static ch::milliseconds lowest_interval = *std::min_element( intervals.begin( ), intervals.end( ) );

			while ( true ) {
				utility::update_function( actors_interval, actors_tick,
					[ & ] { cache_actors( ); /*update_actors( );*/ }
				);
				utility::sleep_short( lowest_interval.count( ) );
			}

			goto loop_start;
		}

		void update_thread( ) {
			static constexpr ch::milliseconds players_interval = ch::milliseconds( 1 );
			static constexpr ch::milliseconds entites_interval = ch::milliseconds( 1 );

			ch::high_resolution_clock::time_point now = ch::high_resolution_clock::now( );

			ch::high_resolution_clock::time_point players_tick = now - players_interval;
			ch::high_resolution_clock::time_point entites_tick = now - entites_interval;

			std::vector<ch::milliseconds> intervals =
			{
				players_interval, entites_interval
			};

			static ch::milliseconds lowest_interval = *std::min_element( intervals.begin( ), intervals.end( ) );

			while ( true ) {

				utility::update_function( players_interval, players_tick,
					[ & ] { update_players( ); }
				);

				//utility::update_function( entites_interval, entites_tick,
				//	[ & ] { update_entities( ); }
				//);

				utility::sleep_short( lowest_interval.count( ) );
			}
		}

		void update_camera( ) {
			auto projection = m_scene_view_state->projection( );

			m_camera->m_rotation.pitch = math::to_deg( std::asin( projection.z_plane.w ) );
			m_camera->m_rotation.yaw = math::to_deg( std::atan2( projection.y_plane.w, projection.x_plane.w ) );
			m_camera->m_rotation.roll = 0.0;
			//logging::print( oxorany( "camera rotation: %d %d %d" ),
			//	m_camera->m_rotation.pitch, m_camera->m_rotation.yaw, m_camera->m_rotation.roll );

			m_camera->m_location.x = projection.m[ 3 ][ 0 ];
			m_camera->m_location.y = projection.m[ 3 ][ 1 ];
			m_camera->m_location.z = projection.m[ 3 ][ 2 ];
			//logging::print( oxorany( "camera location: %d %d %d" ),
			//	m_camera->m_location.x, m_camera->m_location.y, m_camera->m_location.z );

			auto fov = atanf( 1 / m_scene_view_state->field_of_view( ) ) * 2;
			m_camera->m_field_of_view = math::to_deg( fov );
			//logging::print( oxorany( "field of view: %d" ), m_camera->m_field_of_view );
		}

	private:
		game::c_world* m_world{ nullptr };
		game::c_game_state_base* m_game_state{ nullptr };
		game::c_game_instance* m_game_instance{ nullptr };
		game::c_localplayer* m_localplayer{ nullptr };
		game::c_scene_view_state* m_scene_view_state{ nullptr };
		game::c_player_controller* m_player_controller{ nullptr };
		game::c_fort_player_pawn_athena* m_acknowledged_pawn{ nullptr };

		std::unordered_map < game::c_actor*, actor_tag_t > m_global_actors{ };
		std::unordered_set < game::c_actor* > m_current_actors{ };

		bool update_pointers( ) {
			this->m_world = game::c_world::decrypt( );
			if ( !m_world ) return false;

			this->m_game_state = m_world->game_state( );
			if ( !m_game_state ) return false;

			this->m_game_instance = m_world->owning_game_instance( );
			if ( !m_game_instance ) return false;

			this->m_localplayer = m_game_instance->get_localplayer( );
			if ( !m_localplayer ) return false;

			this->m_player_controller = m_localplayer->player_controller( );
			if ( !m_player_controller ) return false;

			this->m_scene_view_state = m_localplayer->get_view_state( );
			if ( !m_scene_view_state ) return false;

			return true;
		}

		bool update_local_player( ) {
			this->m_acknowledged_pawn = m_player_controller->acknowledged_pawn( );
			if ( !m_acknowledged_pawn )
				return false;

			return true;
		}

		void cache_actors( ) {
			m_actor_mutex.lock( );
			std::vector<game::c_fort_player_pawn_athena* > player_cache;
			
			auto levels = m_world->levels( );
			if ( levels.is_valid( ) && driver::memory::is_valid( levels.get_addr( ) ) ) {
				for ( auto level_count = 0; level_count < levels.size( ); level_count++ ) {
					auto level = levels.get( level_count );
					if ( !level ) continue;

					auto actors = level->actors( );
					if ( !actors.is_valid( ) || !driver::memory::is_valid( actors.get_addr( ) ) ) continue;
					if ( actors.size( ) > 10000 ) continue;

					for ( auto actor_count = 0; actor_count < actors.size( ); actor_count++ ) {
						auto actor = actors.get( actor_count );
						if ( !actor ) continue;

						auto player = reinterpret_cast< game::c_fort_player_pawn_athena* >( actor );
						if ( player->is_player( ) ) {
							//auto current_map = m_player_actors.load( std::memory_order_acquire );
							//if ( !current_map ) {
							//	continue;
							//}

							//if ( current_map->find( player ) != current_map->end( ) ) {
							//	continue;
							//}

							//c_player cache_player{};
							//cache_player.m_player = player;
							//cache_player.m_mesh = player->mesh( );
							//if ( !cache_player.m_mesh ) {
							//	continue;
							//}

							//cache_player.m_bone_array = cache_player.m_mesh->bone_array( );
							//if ( !cache_player.m_bone_array.is_valid( ) || !cache_player.m_bone_array.size( ) ) {
							//	continue;
							//}

							player_cache.emplace_back( player );

							//auto new_map = std::make_shared<std::unordered_map<game::c_fort_player_pawn_athena*, c_player>>( *current_map );
							//new_map->emplace( player, cache_player );

							//m_player_actors.store( new_map, std::memory_order_release );
						}
					}
				}
			}

			m_player_cache.update_buffer( std::move( player_cache ) );
			m_actor_mutex.unlock( );
		}

		void update_players( ) {
			m_actor_mutex.lock_shared( );
			auto player_cache = m_player_cache.get_front_buffer_copy( );

			//auto actors = m_player_actors.load( std::memory_order_acquire );
			//if ( !actors ) {
			//	return;
			//}

			std::vector<c_player> players_list;
			players_list.reserve( player_cache.size( ) );

			for ( auto actor : player_cache ) {
				c_player new_player{};
				new_player.m_player = actor;
				new_player.m_mesh = actor->mesh( );
				if ( !new_player.m_mesh ) {
					continue;
				}

				new_player.m_bone_array = new_player.m_mesh->bone_array( );
				if ( !new_player.m_bone_array.is_valid( ) || !new_player.m_bone_array.size( ) ) {
					continue;
				}

				static const int bound_bones[ ] = {
					game::bone::head,
					game::bone::neck_01,
					game::bone::spine_05,
					game::bone::spine_01,
					game::bone::pelvis,
					game::bone::hand_l,
					game::bone::hand_r,
					game::bone::foot_l,
					game::bone::foot_r,
					game::bone::upperarm_l,
					game::bone::upperarm_r,
					game::bone::thigh_l,
					game::bone::thigh_r,
					game::bone::lowerarm_l,
					game::bone::lowerarm_r,
					game::bone::calf_l,
					game::bone::calf_r
				};

				new_player.m_bound_bones.reserve( sizeof( bound_bones ) / sizeof( int ) );

				for ( int bone_idx : bound_bones ) {
					if ( bone_idx >= new_player.m_bone_array.count )
						continue;

					auto bone_pos = new_player.m_mesh->get_bone_location( new_player.m_bone_array, bone_idx );
					new_player.m_bound_bones.push_back( bone_pos );
				}

				new_player.m_head_location = new_player.m_mesh->get_bone_location( new_player.m_bone_array, game::bone::head );

				players_list.emplace_back( new_player );
			}

			m_player_list.update_buffer( std::move( players_list ) );
			m_actor_mutex.unlock_shared( );
		}
	};
}