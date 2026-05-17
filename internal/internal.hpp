#pragma once
#include <imgui.h>
#include <imgui_internal.h>

#undef min
#undef max

namespace internal
{
	struct drawing_t
	{
        void rect( const ImVec2 & pos , const ImVec2 & size , ImU32 col , float thickness , float rounding = 0.0f )
        {
            ImVec2 rounded_pos( std::round( pos.x ) , std::round( pos.y ) );
            ImVec2 rounded_size( std::round( size.x ) , std::round( size.y ) );

            ImVec2 max( rounded_pos.x + rounded_size.x , rounded_pos.y + rounded_size.y );

            auto draw = ImGui::GetBackgroundDrawList( );

            float max_rounding = std::min( rounded_size.x , rounded_size.y ) / 2.0f;
            rounding = std::min( rounding , max_rounding );
            ImU32 outline = IM_COL32( 0 , 0 , 0 , col >> 24 );

            draw->AddRect( rounded_pos , max , outline , rounding , 0 , thickness );

            draw->AddRect(
                ImVec2( rounded_pos.x - 2.f , rounded_pos.y - 2.f ) ,
                ImVec2( max.x + 2.f , max.y + 2.f ) ,
                outline , rounding , 0 , thickness );

            draw->AddRect(
                ImVec2( rounded_pos.x - 1.f , rounded_pos.y - 1.f ) ,
                ImVec2( max.x + 1.f , max.y + 1.f ) ,
                col , rounding , 0 , thickness );
        }


	};

    struct position_t {
        enum e_positions {
            left = 0 ,
            top ,
            right ,
            bottom
        } side;

        internal::position_t( e_positions s ) : side( s ) { }

        ImVec2 get_position( const ImVec2 & box_pos , const ImVec2 & box_size , const ImVec2 & text_size , float gap = 3.0f , float offset = 0.0f ) const
        {
            switch ( side )
            {
            case left:
                return ImVec2(
                    std::round( box_pos.x - gap - text_size.x ) ,
                    std::round( box_pos.y + ( box_size.y * 0.5f ) - ( text_size.y * 0.5f ) )
                );
            case right:
                return ImVec2(
                    std::round( box_pos.x + box_size.x + gap ) ,
                    std::round( box_pos.y + offset )
                );
            case top:
                return ImVec2(
                    std::round( box_pos.x + ( box_size.x * 0.5f ) - ( text_size.x * 0.5f ) ) ,
                    std::round( box_pos.y - text_size.y - gap )
                );
            case bottom:
                return ImVec2(
                    std::round( box_pos.x + ( box_size.x * 0.5f ) - ( text_size.x * 0.5f ) ) ,
                    std::round( box_pos.y + box_size.y + gap + offset )
                );
            }
            return box_pos;
        }
    };

    inline std::vector<position_t> esides = {
        position_t( position_t::left ),
        position_t( position_t::top ),
        position_t( position_t::right ),
        position_t( position_t::bottom ),
        position_t( position_t::left )
    };

    namespace colors {
        inline ImU32 float_to_imvec4( const float color [ 4 ] )
        {
            return ImGui::ColorConvertFloat4ToU32( ImVec4( color [ 0 ] , color [ 1 ] , color [ 2 ] , color [ 3 ] ) );
        }

        inline ImU32 float_to_imvec4( const float color [ 3 ] , float alpha = 1.0f )
        {
            return ImGui::ColorConvertFloat4ToU32( ImVec4( color [ 0 ] , color [ 1 ] , color [ 2 ] , alpha ) );
        }
    }
}