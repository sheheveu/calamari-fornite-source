#pragma once
#include <array>
#include <vector>
#include <atomic>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <chrono>
namespace cache {
	enum class actor_tag_t : std::uint32_t {
		player
	};

	class c_cache_timer {
	private:
		std::chrono::high_resolution_clock::time_point start_time;
		double average_cache_time;
		int cache_count;

	public:
		c_cache_timer( ) : start_time( std::chrono::high_resolution_clock::time_point( ) ), average_cache_time( 0.00 ), cache_count( 0 ) { };
		~c_cache_timer( ) = default;

		void start( ) { start_time = std::chrono::high_resolution_clock::now( ); }
		void end( const std::string& function, int max_ittr, bool debug = false ) {
			const auto end_time = std::chrono::high_resolution_clock::now( );
			const auto duration = std::chrono::duration_cast< std::chrono::microseconds >( end_time - start_time ).count( );

			average_cache_time = ( average_cache_time * cache_count + duration ) / ( cache_count + 1 );
			cache_count++;

			if ( debug )
				logging::print( oxorany( "[%s] average time: %.2f ms over %d itterations" ), function.c_str( ), average_cache_time / 1000.0, cache_count );

			if ( cache_count == max_ittr )
				cache_count = 0;
		}

		double get_average( ) const { return average_cache_time; }
		int count( ) const { return cache_count; }
	};

	class c_camera {
	public:
		c_camera( ) { };
		~c_camera( ) = default;

		game::f_rotator m_rotation;
		game::f_vector m_location;
		float m_field_of_view;
	}; auto m_camera = std::make_unique<c_camera>( );

	class c_player {
	public:
		c_player( ) { };
		~c_player( ) = default;

		game::c_fort_player_pawn_athena* m_player;
		game::c_skeletal_mesh_component* m_mesh;
		game::tarray<game::f_transform> m_bone_array;
		game::fbox_sphere_bounds m_bounds;
		game::f_vector m_base_location;
		game::f_vector m_head_location;
		game::f_vector2d m_base_screen;
		game::f_vector2d m_head_screen;
		std::vector<game::f_vector> m_bound_bones;
		float m_distance;
	};

	template<typename T>
	class double_buffered_cache {
	public:
		double_buffered_cache( )
			: m_front_index( 0 ) {
		}

		std::vector<T> get_front_buffer_copy( ) const {
			int front_idx = m_front_index.load( std::memory_order_acquire );
			return m_buffers[ front_idx ];
		}

		std::vector<T>& get_back_buffer( ) {
			int front_idx = m_front_index.load( std::memory_order_relaxed );
			return m_buffers[ 1 - front_idx ];
		}

		void swap_buffers( ) {
			int current_front = m_front_index.load( std::memory_order_relaxed );
			m_front_index.store( 1 - current_front, std::memory_order_release );
		}

		void reset( ) {
			m_buffers[ 0 ].clear( );
			m_buffers[ 1 ].clear( );
			m_front_index.store( 0, std::memory_order_release );
		}

		void update_buffer( std::vector<T>&& new_data ) {
			auto& back_buffer = get_back_buffer( );
			back_buffer = std::move( new_data );
			swap_buffers( );
		}

		void update_buffer( const std::vector<T>& new_data ) {
			auto& back_buffer = get_back_buffer( );
			back_buffer = new_data;
			swap_buffers( );
		}

		size_t size( ) const {
			int front_idx = m_front_index.load( std::memory_order_acquire );
			return m_buffers[ front_idx ].size( );
		}

		bool empty( ) const {
			int front_idx = m_front_index.load( std::memory_order_acquire );
			return m_buffers[ front_idx ].empty( );
		}

		bool has_data( ) const {
			return !empty( );
		}

	private:
		std::array<std::vector<T>, 2> m_buffers;
		std::atomic<int> m_front_index;
	};
}