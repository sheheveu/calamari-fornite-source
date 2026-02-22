#pragma once

namespace render {
	class c_render {
	public:
		c_render( ) { }
		~c_render( ) = default;

		bool create( ) {
			MessageBoxA(
				NULL,
				oxorany( "This program uses Discord's overlay functionality\n\nTo enable:\n1. Open Discord Settings -> Game Overlay\n2. Toggle 'Enable in-game overlay' to ON\n3. Tab into your game to register the overlay\n\nThis integration provides overlay functionality for our software." ),
				oxorany( "Calamari Overlay Functionality" ),
				MB_OK | MB_ICONINFORMATION
			);

			constexpr auto overlay_timeout = 30000;
			const auto start_time = GetTickCount64( );
			auto last_log_time = start_time;

			logging::print( oxorany( "Waiting for overlay module.." ) );

			while ( !m_overlay ) {
				this->m_overlay = FindWindowA( oxorany( "Chrome_WidgetWin_1" ), oxorany( "Discord Overlay" ) );

				if ( !m_overlay ) {
					const auto elapsed = GetTickCount64( ) - start_time;
					if ( elapsed >= overlay_timeout ) {
						logging::print( oxorany( "Could not locate Discord overlay window (timeout)" ) );
						logging::print( oxorany( "Ensure Discord is running and overlay is enabled" ) );
						logging::print( oxorany( "Settings -> Game Overlay -> Enable in-game overlay" ) );
						return false;
					}

					if ( GetTickCount64( ) - last_log_time >= 5000 ) {
						logging::print( oxorany( "Still waiting for module (%ds remaining)" ), ( overlay_timeout - elapsed ) / 1000 );
						last_log_time = GetTickCount64( );
					}

					Sleep( 100 );
				}
			}

			DXGI_SWAP_CHAIN_DESC sd;
			ZeroMemory( &sd, sizeof( sd ) );

			sd.BufferCount = 1;
			sd.BufferDesc.Width = 0;
			sd.BufferDesc.Height = 0;
			sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			sd.BufferDesc.RefreshRate.Numerator = 60;
			sd.BufferDesc.RefreshRate.Denominator = 1;
			sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
			sd.OutputWindow = m_overlay;
			sd.SampleDesc.Count = 1;
			sd.SampleDesc.Quality = 0;
			sd.Windowed = TRUE;

			D3D_FEATURE_LEVEL feature_level;
			const D3D_FEATURE_LEVEL feature_array[ 2 ] = {
				D3D_FEATURE_LEVEL_11_0,
				D3D_FEATURE_LEVEL_10_0
			};

			if ( D3D11CreateDeviceAndSwapChain(
				nullptr, D3D_DRIVER_TYPE_HARDWARE,
				nullptr,
				0,
				feature_array,
				2,
				D3D11_SDK_VERSION,
				&sd,
				&m_swap_chain,
				&m_device,
				&feature_level,
				&m_device_context
			) != S_OK ) {
				logging::print( oxorany( "D3D render is invalid." ) );
				return false;
			}

			ID3D11Texture2D* back_buffer;
			m_swap_chain->GetBuffer( 0, IID_PPV_ARGS( &back_buffer ) );
			if ( back_buffer ) {
				m_device->CreateRenderTargetView( back_buffer, NULL, &m_render_target_view );
				back_buffer->Release( );
			}

			IMGUI_CHECKVERSION( );
			ImGui::CreateContext( );
			if ( !ImGui_ImplWin32_Init( m_overlay ) ) {
				logging::print( oxorany( "Win32 render is invalid." ) );
				return false;
			}

			if ( !ImGui_ImplDX11_Init( m_device, m_device_context ) ) {
				logging::print( oxorany( "DX11 render is invalid." ) );
				return false;
			}

			return true;
		}

		void update( ) {
loopstart:
			constexpr std::uint32_t flag = 0x0001;
			constexpr std::uint32_t wm_quit = 0x0012;

			ZeroMemory( &m_msg, sizeof( MSG ) );

			while ( this->m_msg.message != wm_quit ) {
				if ( PeekMessageA( &this->m_msg, this->m_overlay, 0, 0, flag ) ) {
					TranslateMessage ( &this->m_msg );
					DispatchMessageA ( &this->m_msg );
				}

				//this->update_cursor( );
				this->begin_scene( );
				{
					//if ( this->get_screen_status( ) ) {
						//NotifyManager::get( ).draw( );

						//if ( g_vars->ui.menu ) g_interface->draw_interface( );

						//ImFont* font = fonts[ visuals ].get( g_vars->fonts.visuals_medium_size );
						//if ( !font )
						//	continue;

						//ImGui::PushFont( font );

						g_visual->render_players( );
						//g_visual->render_world( );

						//ImGui::PopFont( );
					//}
				}
				this->end_scene( );
			}

			this->cleanup( );
			goto loopstart;
		}

	private:
		IDXGISwapChain* m_swap_chain{ };
		ID3D11Device* m_device{ };
		ID3D11DeviceContext* m_device_context{ };
		ID3D11RenderTargetView* m_render_target_view{ };

		MSG m_msg{ };
		HWND m_overlay{ };

		void begin_scene( ) {
			ImGui_ImplDX11_NewFrame( );
			ImGui_ImplWin32_NewFrame( );
			ImGui::NewFrame( );
		}

		void end_scene( ) {
			ImGui::Render( );

			const float clear_color_with_alpha[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
			m_device_context->OMSetRenderTargets( 1, &m_render_target_view, NULL );
			m_device_context->ClearRenderTargetView( m_render_target_view, clear_color_with_alpha );

			ImGui_ImplDX11_RenderDrawData( ImGui::GetDrawData( ) );

			m_swap_chain->Present( /*g_vars->ui.vsync ? DXGI_SWAP_EFFECT_SEQUENTIAL : */DXGI_SWAP_EFFECT_DISCARD, NULL );
		}

		void cleanup( ) {
			this->begin_scene( );
			this->end_scene( );

			ImGui_ImplDX11_Shutdown( );
			ImGui_ImplWin32_Shutdown( );
			ImGui::DestroyContext( );

			m_render_target_view->Release( );
			m_swap_chain->Release( );
			m_device_context->Release( );
			m_device->Release( );

			DestroyWindow( m_overlay );
			ExitProcess( -1 );
		}

		bool get_screen_status( ) {
			if ( g_driver->m_process_window == GetForegroundWindow( ) ) {
				return true;
			}

			if ( g_driver->m_process_window == GetActiveWindow( ) ) {
				return true;
			}

			if ( GetActiveWindow( ) == GetForegroundWindow( ) ) {
				return true;
			}

			return false;
		}

		void update_cursor( ) {
			ImGuiIO& io = ImGui::GetIO( );
			static bool previous_keys_down[ 256 ] = { false };

			io.MouseDown[ 0 ] = GetAsyncKeyState( VK_LBUTTON ) & 0x8000;
			io.MouseDown[ 1 ] = GetAsyncKeyState( VK_RBUTTON ) & 0x8000;
			io.MouseDown[ 2 ] = GetAsyncKeyState( VK_MBUTTON ) & 0x8000;
			io.MouseDown[ 3 ] = GetAsyncKeyState( VK_XBUTTON1 ) & 0x8000;
			io.MouseDown[ 4 ] = GetAsyncKeyState( VK_XBUTTON2 ) & 0x8000;

			POINT cursorPos;
			GetCursorPos( &cursorPos );
			ScreenToClient( m_overlay, &cursorPos );
			io.MousePos = ImVec2( static_cast< float >( cursorPos.x ), static_cast< float >( cursorPos.y ) );

			io.AddKeyEvent( ImGuiKey_ModShift, ( GetAsyncKeyState( VK_SHIFT ) & 0x8000 ) != 0 );
			io.AddKeyEvent( ImGuiKey_ModCtrl, ( GetAsyncKeyState( VK_CONTROL ) & 0x8000 ) != 0 );
			io.AddKeyEvent( ImGuiKey_ModAlt, ( GetAsyncKeyState( VK_MENU ) & 0x8000 ) != 0 );

			for ( int i = 0; i < 256; i++ ) {
				bool key_down = ( GetAsyncKeyState( i ) & 0x8000 ) != 0;

				if ( key_down != previous_keys_down[ i ] ) {
					ImGuiKey imgui_key = ImGuiKey_None;

					switch ( i ) {
						case VK_BACK: imgui_key = ImGuiKey_Backspace; break;
						case VK_DELETE: imgui_key = ImGuiKey_Delete; break;
						case VK_RETURN: imgui_key = ImGuiKey_Enter; break;
						case VK_ESCAPE: imgui_key = ImGuiKey_Escape; break;
						case VK_TAB: imgui_key = ImGuiKey_Tab; break;
						case VK_LEFT: imgui_key = ImGuiKey_LeftArrow; break;
						case VK_RIGHT: imgui_key = ImGuiKey_RightArrow; break;
						case VK_UP: imgui_key = ImGuiKey_UpArrow; break;
						case VK_DOWN: imgui_key = ImGuiKey_DownArrow; break;
						case VK_HOME: imgui_key = ImGuiKey_Home; break;
						case VK_END: imgui_key = ImGuiKey_End; break;
						case VK_PRIOR: imgui_key = ImGuiKey_PageUp; break;
						case VK_NEXT: imgui_key = ImGuiKey_PageDown; break;
						case VK_INSERT: imgui_key = ImGuiKey_Insert; break;
						case VK_SPACE: imgui_key = ImGuiKey_Space; break;
						default:
							if ( i >= 'A' && i <= 'Z' ) {
								imgui_key = ( ImGuiKey )( ImGuiKey_A + ( i - 'A' ) );
							}
							else if ( i >= '0' && i <= '9' ) {
								imgui_key = ( ImGuiKey )( ImGuiKey_0 + ( i - '0' ) );
							}
							break;
					}

					if ( imgui_key != ImGuiKey_None ) {
						io.AddKeyEvent( imgui_key, key_down );
					}

					if ( key_down && !previous_keys_down[ i ] ) {
						if ( i >= 'A' && i <= 'Z' ) {
							bool shift_pressed = ( GetAsyncKeyState( VK_SHIFT ) & 0x8000 ) != 0;
							bool caps_lock = ( GetKeyState( VK_CAPITAL ) & 0x0001 ) != 0;

							if ( !shift_pressed && !caps_lock ) {
								io.AddInputCharacter( static_cast< ImWchar >( i + 32 ) );
							}
							else {
								io.AddInputCharacter( static_cast< ImWchar >( i ) );
							}
						}
						else if ( i >= '0' && i <= '9' ) {
							io.AddInputCharacter( static_cast< ImWchar >( i ) );
						}
						else if ( i == VK_SPACE ) {
							io.AddInputCharacter( static_cast< ImWchar >( ' ' ) );
						}
					}
				}

				previous_keys_down[ i ] = key_down;
			}
		}
	};

}