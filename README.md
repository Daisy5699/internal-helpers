# example
```cpp
auto rendering::c_rendering::render_visuals( ) -> void
    {
        if ( !storage::visuals::enabled )
            return;

        SDK::UWorld * world = SDK::UWorld::GetWorld( );
        if ( !world || !world->GameState || !world->OwningGameInstance )
            return;

        SDK::AGameStateBase * game_state = world->GameState;
        SDK::UGameInstance * owning_game_instance = world->OwningGameInstance;

        if ( owning_game_instance->LocalPlayers.Num( ) == 0 || !owning_game_instance->LocalPlayers [ 0 ] )
            return;

        SDK::ULocalPlayer * local_player = owning_game_instance->LocalPlayers [ 0 ];
        if ( !local_player->PlayerController )
            return;

        SDK::APawn * local_pawn = local_player->PlayerController->AcknowledgedPawn;
        SDK::TArray<SDK::APlayerState *> player_array = game_state->PlayerArray;
        auto * draw_list = ImGui::GetBackgroundDrawList( );

        for ( int i = 0; i < player_array.Num( ); i++ )
        {
            auto * player_state = player_array [ i ];
            if ( !player_state )
                continue;

            auto * pawn = player_state->PawnPrivate;
            if ( !pawn || pawn == local_pawn )
                continue;

            auto * character = static_cast< SDK::ACharacter * >( pawn );
            if ( !character || !character->Mesh )
                continue;

            SDK::FVector actor_location = character->K2_GetActorLocation( );

            float half_height = 90.0f;
            if ( character->RootComponent )
            {
                half_height = 85.f;
            }

            SDK::FVector world_top = { actor_location.X, actor_location.Y, actor_location.Z + half_height + 10.f };
            SDK::FVector world_bottom = { actor_location.X, actor_location.Y, actor_location.Z - half_height - 5.f };

            SDK::FVector2D screen_top , screen_bottom;

            if ( !local_player->PlayerController->ProjectWorldLocationToScreen( world_top , &screen_top , true ) )
                continue;

            if ( !local_player->PlayerController->ProjectWorldLocationToScreen( world_bottom , &screen_bottom , true ) )
                continue;

            const float height = screen_bottom.Y - screen_top.Y;
            if ( height <= 0.5f || height > 2000.f )
                continue;

            const float width = height * 0.45f;

            ImVec2 pos = ImVec2( screen_top.X - ( width / 2.f ) , screen_top.Y );
            ImVec2 size = ImVec2( width , height );

            if ( storage::visuals::bounding_box )
            {
                if ( storage::visuals::box_fill )
                {
                    draw_list->AddRectFilled( pos , { pos.x + size.x, pos.y + size.y } , IM_COL32( 0 , 0 , 0 , 60 ) );
                }

                internal::drawing_t drawing;
                drawing.rect( pos , { pos.x + size.x, pos.y + size.y } , IM_COL32_WHITE , 1.0f , 0.0f );
            }
        }
    }

```
