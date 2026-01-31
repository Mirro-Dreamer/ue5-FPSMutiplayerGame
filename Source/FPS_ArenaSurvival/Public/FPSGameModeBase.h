#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FPSGameModeBase.generated.h"

// 游戏状态枚举（网络同步）
UENUM(BlueprintType)
enum class EMultiplayerGameState : uint8
{
    WaitingForPlayers,    // 等待玩家加入
    WaitingForWeapons,    // 等待玩家拿武器
    InProgress,          // 游戏中
    GameOver             // 游戏结束
};

UCLASS(Blueprintable, BlueprintType)
class FPS_ARENASURVIVAL_API AFPSGameModeBase : public AGameModeBase
{
    GENERATED_BODY()

public:
    AFPSGameModeBase();

protected:
    UFUNCTION(BlueprintCallable, Category = "LanGame")
    void HostLanGame();

    UFUNCTION(BlueprintCallable, Category = "LanGame")
    void JoinLanGame(FString address);

    // =============== 新增多人游戏功能 ===============

public:
    // 网络复制属性
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    // 玩家加入时调用
    virtual void PostLogin(APlayerController* NewPlayer) override;

    // 玩家离开时调用
    virtual void Logout(AController* Exiting) override;

    // 游戏状态（网络同步）
    UPROPERTY(ReplicatedUsing = OnRep_GameState, BlueprintReadOnly, Category = "Multiplayer")
    EMultiplayerGameState MultiplayerGameState;

    // 玩家准备状态（谁拿了武器）
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Multiplayer")
    int32 PlayersWithWeapon;

    // 玩家分数（可以用PlayerState存储，这里简化）
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Multiplayer")
    TArray<int32> PlayerScores;

    // RPC函数：玩家拿到武器
    UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Multiplayer")
    void Server_PlayerGotWeapon(APlayerController* Player);

    // RPC验证函数（必须声明）
    bool Server_PlayerGotWeapon_Validate(APlayerController* Player);

    // RPC函数：玩家击杀敌人
    UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Multiplayer")
    void Server_PlayerScored(APlayerController* Player, int32 Points);

    // RPC验证函数（必须声明）
    bool Server_PlayerScored_Validate(APlayerController* Player, int32 Points);

    // RPC函数：开始游戏（当两个玩家都拿到武器）
    UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Multiplayer")
    void Server_StartGame();

    // 多播：通知所有客户端游戏开始
    UFUNCTION(NetMulticast, Reliable, Category = "Multiplayer")
    void Multicast_OnGameStarted();

    // 多播：通知游戏结束
    UFUNCTION(NetMulticast, Reliable, Category = "Multiplayer")
    void Multicast_OnGameOver(const FString& WinnerName);

    // 蓝图可覆盖的事件
    UFUNCTION(BlueprintNativeEvent, Category = "Multiplayer")
    void OnMultiplayerGameStarted();

    virtual void OnMultiplayerGameStarted_Implementation() {}

    UFUNCTION(BlueprintNativeEvent, Category = "Multiplayer")
    void OnMultiplayerGameOver(const FString& WinnerName);

    virtual void OnMultiplayerGameOver_Implementation(const FString& WinnerName) {}

    UFUNCTION(BlueprintNativeEvent, Category = "Multiplayer")
    void OnPlayerJoined();

    virtual void OnPlayerJoined_Implementation() {}

protected:
    // 当游戏状态改变时（网络回调）
    UFUNCTION()
    void OnRep_GameState();

    // 检查是否可以开始游戏
    void CheckGameStartCondition();

    // 生成敌人（服务器端）
    void SpawnEnemies(int32 Count);

    // 检查游戏结束条件
    void CheckGameEndCondition();
};