#include <impl/includes.h>

int main( ) {
	SetConsoleTitleA( oxorany( "calamari-fortnite" ) );
	SetUnhandledExceptionFilter( crash::crash_handler );

	auto std_handle = GetStdHandle( STD_OUTPUT_HANDLE );
	DWORD mode;
	GetConsoleMode( std_handle, &mode );
	mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode( std_handle, mode );

	CONSOLE_FONT_INFOEX cfi{ };
	cfi.cbSize = sizeof( cfi );
	cfi.nFont = 0;
	cfi.dwFontSize.X = 8;
	cfi.dwFontSize.Y = 15;
	cfi.FontFamily = FF_DONTCARE;
	cfi.FontWeight = FW_NORMAL;
	wcscpy_s( cfi.FaceName, L"Raster Fonts" );
	SetCurrentConsoleFontEx( GetStdHandle( STD_OUTPUT_HANDLE ), FALSE, &cfi );

	if ( !g_driver->create( ) ) {
		logging::print( oxorany( "Could not create communication" ) );
		return std::getchar( );
	}

	if ( !g_driver->initialize( ) ) {
		logging::print( oxorany( "Could not initialize communication." ) );
		return std::getchar( );
	}

	if ( !g_driver->is_active( ) ) {
		logging::print( oxorany( "Could not verify driver status." ) );
		return std::getchar( );
	}

	logging::print( oxorany( "Successfully initialized communication" ) );
	logging::print( oxorany( "Press F8 when you're ready to inject" ) );

	while ( true ) {
		if ( GetAsyncKeyState( VK_F8 ) )
			break;
	}
	
	if ( !g_driver->attach_process( oxorany( L"FortniteClient-Win64-Shipping.exe" ) ) ) {
		logging::print( oxorany( "Could not attach to process." ) );
		return std::getchar( );
	}

	logging::print( oxorany( "Successfully attached to Fortnite" ) );

	if ( !g_screen->get_dimensions( ) ) {
		logging::print( oxorany( "Could not get screen dimensions." ) );
		return std::getchar( );
	}

	if ( !g_render->create( ) ) {
		logging::print( oxorany( "Could not create render." ) );
		return std::getchar( );
	}

	logging::print( oxorany( "Successfully initialized overlay" ) );
	std::jthread( [ & ] ( ) -> void { g_cache->update_world( ); } ).detach( );
	std::jthread( [ & ] ( ) -> void { g_cache->update_cache( ); } ).detach( );
	std::jthread( [ & ] ( ) -> void { g_cache->update_thread( ); } ).detach( );
	std::jthread( [ & ] ( ) -> void { g_render->update( ); } ).detach( );

	return std::getchar( );
}