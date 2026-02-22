#pragma once

namespace screen {
	class c_screen {
	public:
		c_screen( ) { }
		~c_screen( ) = default;

		int m_width{ };
		int m_height{ };

		int m_width_center{ };
		int m_height_center{ };

		RECT m_rect{ };

		bool get_dimensions( ) {
			const auto result = GetWindowRect( g_driver->m_process_window, &this->m_rect );
			if ( !result )
				return false;

			this->m_width = m_rect.right - m_rect.left;
			this->m_height = m_rect.bottom - m_rect.top;

			this->m_width_center = m_width / 2;
			this->m_height_center = m_height / 2;
			return true;
		}

		bool in_screen( const game::f_vector2d& position ) const {
			return position.x < m_width && position.y < m_height;
		}
	};
}