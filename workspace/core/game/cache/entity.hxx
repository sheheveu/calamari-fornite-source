#pragma once

namespace cache {
	namespace entity {
		c_player update_player( game::c_fort_player_pawn_athena* player ) {
			auto mesh = player->mesh( );
			if ( !mesh ) return {};

			auto bone_array = mesh->bone_array( );
			if ( !bone_array.is_valid( ) ) return {};

			auto base_location = mesh->get_bone_location( bone_array, game::bone::root );
			auto head_location = mesh->get_bone_location( bone_array, game::bone::vb_head_fx );
			//  if ( !base_location.is_valid( ) || !head_location.is_valid( ) ) return {};

			auto distance = m_camera->m_location.distance_to( base_location );

			c_player actor { };
			actor.m_player = player;
			actor.m_base_location = base_location;
			actor.m_head_location = head_location;
			actor.m_distance = distance;

			return actor;
		}
	}
}