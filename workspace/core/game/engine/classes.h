#pragma once
#define current_class reinterpret_cast<std::uint64_t>( this )

#define declare_member(type, name, offset) type name() { return g_driver->read<type>( current_class + offset ); } 
#define declare_member_bit(Bit, Name, Offset) bool Name( ) { return bool( g_driver->read<char>( current_class + Offset) & (1 << Bit)); }

#define apply_member(type, name, offset) void name( type val ) { g_driver->write<type>( current_class + offset, val); }
#define apply_member_bit(Bit, Name, Offset) void Name( bool Value ) { g_driver->write<char>( g_driver->read<char>( current_class + Offset) | (1 << Bit), Value); }
#define apply_member_array(type, name, offset) void name(int index, type val) { g_driver->write<type>(current_class + offset + (index * sizeof(type)), val); }

namespace game {
	class c_object {

	};

	class c_actor : public c_object {
	public:
	};

	class c_pawn : public c_actor {
	public:
	};

	class c_actor_component : public c_object {
	public:
	};

	class c_scene_component : public c_actor_component {
	public:
		declare_member( f_vector, component_velocity, offsets::component_velocity );
		declare_member( f_vector, relative_location, offsets::relative_location );
		declare_member( f_rotator, relative_rotation, offsets::relative_rotation );
		declare_member( f_transform, component_to_world, offsets::component_to_world );
	};

	class c_primitive_component : public c_scene_component {
	public:
	};

	class c_mesh_component : public c_primitive_component {
	public:
		fbox_sphere_bounds get_bounds( ) {
			fbox_sphere_bounds bounds{ };

			*reinterpret_cast< __m128* >( &bounds.origin ) = g_driver->read<__m128>( ( std::uintptr_t )this + 0x108 );
			*reinterpret_cast< uint64_t* >( reinterpret_cast< uint8_t* >( &bounds.origin ) + 0x10 ) = g_driver->read<uint64_t>( ( std::uintptr_t )this + 0x118 );

			*reinterpret_cast< __m128* >( &bounds.box_extent ) = g_driver->read<__m128>( ( std::uintptr_t )this + 0x120 );
			*reinterpret_cast< uint64_t* >( reinterpret_cast< uint8_t* >( &bounds.box_extent ) + 0x10 ) = g_driver->read<uint64_t>( ( std::uintptr_t )this + 0x130 );

			bounds.sphere_radius = g_driver->read<double>( ( std::uintptr_t )this + 0x138 );

			return bounds;
		}
	};

	class c_skinned_mesh_component : public c_mesh_component {
	public:
		declare_member( tarray<f_transform>, bone_array, offsets::bone_array );
		declare_member( tarray<f_transform>, bone_array2, offsets::bone_array + 0x10 );

		f_vector get_bone_location( tarray < f_transform > bone_array, std::uint32_t bone_index ) {
			auto component_to_world = this->component_to_world( );
			//component_to_world.fix_scaler( );

			auto bones = g_driver->read( current_class + offsets::bone_array );
			if ( !bones ) {
				bones = g_driver->read( current_class + offsets::bone_array + 0x10 );
			}

			auto bone = g_driver->read<f_transform >( bones + ( bone_index * 0x60 ) );
			auto matrix = bone.to_matrix( ).to_multiplication(
				component_to_world.to_matrix( )
			);

			return matrix.w_plane;
		}

		f_rotator get_bone_rotation( tarray < f_transform > bone_array, std::uint32_t bone_index ) {
			auto component_to_world = this->component_to_world( );
			component_to_world.fix_scaler( );

			auto bone = bone_array.get( bone_index );
			auto matrix = bone.to_matrix( ).to_multiplication(
				component_to_world.to_matrix( )
			);

			float pitch, yaw, roll;
			pitch = atan2( -matrix.m[ 2 ][ 1 ], sqrt( matrix.m[ 0 ][ 1 ] * matrix.m[ 0 ][ 1 ] + matrix.m[ 1 ][ 1 ] * matrix.m[ 1 ][ 1 ] ) );
			yaw = atan2( matrix.m[ 0 ][ 1 ], matrix.m[ 1 ][ 1 ] );
			roll = atan2( matrix.m[ 2 ][ 0 ], matrix.m[ 2 ][ 2 ] );

			pitch = pitch * ( 180.0f / std::numbers::pi );
			yaw = yaw * ( 180.0f / std::numbers::pi );
			roll = roll * ( 180.0f / std::numbers::pi );

			return f_rotator( pitch, yaw, roll );
		}
	};

	class c_skeletal_mesh_component : public c_skinned_mesh_component {
	public:
	};

	class c_character : public c_pawn {
	public:
		declare_member( c_skeletal_mesh_component*, mesh, offsets::mesh );
	};

	class c_fgf_character : public c_character {
	public:
	};

	class c_fort_pawn : public c_fgf_character {
	public:
	};

	class c_fort_player_pawn : public c_fort_pawn {
	public:
	};

	class c_fort_player_pawn_athena : public c_fort_player_pawn {
	public:
		declare_member( float, revive_from_dbno_time, offsets::revive_from_dbno_time );

		bool is_player( ) {
			auto revive_from_dbno_time = this->revive_from_dbno_time( );
			if ( revive_from_dbno_time != 10.f )
				return false;
			return true;
		}
	};

	class c_scene_view_state : public c_object {
	public:
		declare_member( f_matrix, projection, offsets::projection );
		declare_member( double, field_of_view, offsets::field_of_view );
	};

	class c_controller : public c_object {
	public:
	};

	class c_player_controller : public c_controller {
	public:
		declare_member( c_fort_player_pawn_athena*, acknowledged_pawn, offsets::acknowledged_pawn );
	};

	class c_player_state : public c_object {
	public:

	};

	class c_player : public c_object {
	public:
		declare_member( c_player_controller*, player_controller, offsets::player_controller );
	};

	class c_localplayer : public c_player {
	public:
		declare_member( tarray<c_scene_view_state*>, view_state, offsets::view_state );

		c_scene_view_state* get_view_state( ) {
			return view_state( ).get( 1 );
		}
	};

	class c_game_state_base : public c_object {
	public:
		declare_member( tarray<c_player_state*>, player_array, offsets::player_array );
	};

	class c_game_instance : public c_object {
	public:
		declare_member( tarray<c_localplayer*>, localplayers, offsets::localplayers );

		c_localplayer* get_localplayer( ) {
			return this->localplayers( ).get( 0 );
		}
	};

	class c_level : public c_object {
	public:
		declare_member( tarray<c_actor*>, actors, offsets::actors );
	};

	class c_world {
	public:
		declare_member( c_game_state_base*, game_state, offsets::game_state );
		declare_member( c_game_instance*, owning_game_instance, offsets::game_instance );
		declare_member( tarray<c_level*>, levels, offsets::levels );

		static c_world* decrypt( ) {
			auto world = g_driver->read< std::uint64_t >( g_driver->m_base_address + offsets::g_world );
			return reinterpret_cast< c_world* >( ~__ROL8__( world ^ 0x913F0DAFLL, 51 ) );
		}
	};
}