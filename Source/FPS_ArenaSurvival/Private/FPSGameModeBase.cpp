#include "FPSGameModeBase.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"

AFPSGameModeBase::AFPSGameModeBase()
{
    // 启用网络复制
    bReplicates = true;
    PlayersWithWeapon = 0;
    MultiplayerGameState = EMultiplayerGameState::WaitingForPlayers;

    // 初始化玩家分数数组
    PlayerScores.Empty();
}

void AFPSGameModeBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AFPSGameModeBase, MultiplayerGameState);
    DOREPLIFETIME(AFPSGameModeBase, PlayersWithWeapon);
    DOREPLIFETIME(AFPSGameModeBase, PlayerScores);
}

void AFPSGameModeBase::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);

    if (HasAuthority()) // 只在服务器执行
    {
        UE_LOG(LogTemp, Log, TEXT("Player joined: %s"), *NewPlayer->GetName());

        // 初始化玩家分数
        PlayerScores.Add(0);

        // 通知蓝图
        OnPlayerJoined();

        // 如果已有两个玩家，进入等待武器状态
        if (GetNumPlayers() >= 2)
        {
            MultiplayerGameState = EMultiplayerGameState::WaitingForWeapons;
            UE_LOG(LogTemp, Log, TEXT("Waiting for players to pick up weapons"));
        }
    }
}

void AFPSGameModeBase::Logout(AController* Exiting)
{
    Super::Logout(Exiting);

    if (HasAuthority())
    {
        // 玩家离开时减少计数
        if (GetNumPlayers() < 2)
        {
            MultiplayerGameState = EMultiplayerGameState::WaitingForPlayers;
        }
    }
}

void AFPSGameModeBase::Server_PlayerGotWeapon_Implementation(APlayerController* Player)
{
    if (!HasAuthority()) return;

    PlayersWithWeapon++;
    UE_LOG(LogTemp, Log, TEXT("Player got weapon. Total: %d"), PlayersWithWeapon);

    CheckGameStartCondition();
}

bool AFPSGameModeBase::Server_PlayerGotWeapon_Validate(APlayerController* Player)
{
    return Player != nullptr;
}

void AFPSGameModeBase::CheckGameStartCondition()
{
    if (PlayersWithWeapon >= 2 && MultiplayerGameState == EMultiplayerGameState::WaitingForWeapons)
    {
        Server_StartGame();
    }
}

void AFPSGameModeBase::Server_StartGame_Implementation()
{
    if (!HasAuthority()) return;

    MultiplayerGameState = EMultiplayerGameState::InProgress;
    UE_LOG(LogTemp, Log, TEXT("Game Started!"));

    // 通知所有客户端
    Multicast_OnGameStarted();

    // 生成初始敌人
    SpawnEnemies(2);
}

void AFPSGameModeBase::Multicast_OnGameStarted_Implementation()
{
    // 所有客户端都会执行
    OnMultiplayerGameStarted();
}

void AFPSGameModeBase::Server_PlayerScored_Implementation(APlayerController* Player, int32 Points)
{
    if (!HasAuthority()) return;

    // 查找玩家索引 - 正确方法
    int32 PlayerIndex = 0;
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        if (APlayerController* PC = It->Get())
        {
            if (PC == Player)
            {
                // 确保数组大小足够
                if (PlayerScores.Num() <= PlayerIndex)
                {
                    PlayerScores.SetNum(PlayerIndex + 1);
                }

                PlayerScores[PlayerIndex] += Points;
                UE_LOG(LogTemp, Log, TEXT("Player %d scored! Total: %d"), PlayerIndex, PlayerScores[PlayerIndex]);

                // 检查是否获胜（3分）
                if (PlayerScores[PlayerIndex] >= 3)
                {
                    FString WinnerName = Player->PlayerState ? Player->PlayerState->GetPlayerName() : TEXT("Player");
                    Multicast_OnGameOver(WinnerName);
                }
                break;
            }
            PlayerIndex++;
        }
    }
}

bool AFPSGameModeBase::Server_PlayerScored_Validate(APlayerController* Player, int32 Points)
{
    return Player != nullptr && Points > 0;
}

void AFPSGameModeBase::Multicast_OnGameOver_Implementation(const FString& WinnerName)
{
    MultiplayerGameState = EMultiplayerGameState::GameOver;
    // 调用蓝图事件
    OnMultiplayerGameOver(WinnerName);
}

void AFPSGameModeBase::OnRep_GameState()
{
    // 游戏状态变化时的处理
    UE_LOG(LogTemp, Log, TEXT("GameState changed to: %d"), (int32)MultiplayerGameState);
}

void AFPSGameModeBase::SpawnEnemies(int32 Count)
{
    // 这里先留空，我们在蓝图里实现具体的生成逻辑
    UE_LOG(LogTemp, Log, TEXT("Should spawn %d enemies (implement in blueprint)"), Count);
}

void AFPSGameModeBase::CheckGameEndCondition()
{
    // 检查游戏结束条件
}

void AFPSGameModeBase::HostLanGame()
{
    //通过服务器方式进入关卡
    GetWorld()->ServerTravel("/Game/Maps/MainLevel?Listen");
    UE_LOG(LogTemp, Log, TEXT("Hosting LAN game"));
}

void AFPSGameModeBase::JoinLanGame(FString address)
{
    APlayerController* LocalPlayerController = GetGameInstance()->GetFirstLocalPlayerController();
    if (LocalPlayerController) {
        LocalPlayerController->ClientTravel(address, TRAVEL_Absolute);
    }
    UE_LOG(LogTemp, Log, TEXT("Joining LAN game at: %s"), *address);
}