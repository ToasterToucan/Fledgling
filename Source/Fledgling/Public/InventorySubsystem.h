#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "InventoryTypes.h"
#include "CombatTypes.h"
#include "SaveGameParent.h"
#include "Blueprint/UserWidget.h"
#include "InventorySubsystem.generated.h"

UCLASS()
class FLEDGLING_API UInventorySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	public:
	// +++++++++++++++++++++++ VARIABLES +++++++++++++++++++++++
	// The card choices the player has made for each amber.
	TArray<FAmberCardSelection> amber_card_choices;

	// The player's currently equipped items.
	TArray<FInvItem> equipped_ambers;
	TArray<FInvItem> equipped_companions;
	TArray<FInvItem> equipped_weapon;		// Stored in an array for consistency's sake. Also allows for future double weapon allowances!

	// The player's unlocked items. EXCLUDES equipped items.
	TArray<FInvItem> unlocked_ambers;
	TArray<FInvItem> unlocked_companions;
	TArray<FInvItem> unlocked_weapons;


	// Data tables! For looking up item info.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(RowType = "FAmber"))
	TObjectPtr<UDataTable> DT_ambers;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(RowType = "FCompanion"))
	TObjectPtr<UDataTable> DT_companions;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(RowType = "FWeapon"))
	TObjectPtr<UDataTable> DT_weapons;


	// please work
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> inv_widget_type;

	UPROPERTY()
	TObjectPtr<UUserWidget> inv_widget;


	// +++++++++++++++++++++++ SAVE/LOAD +++++++++++++++++++++++
	/** Save all inventory data to file and instance. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Save/Load")
	void SaveInventory(USaveGameParent* save_ref);

	/** Load all inventory data from file. **The inventory will never load from the instance. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Save/Load")
	void LoadInventory(USaveGameParent* save_ref);


	// +++++++++++++++++++++++ AMBER CARD CHOICE +++++++++++++++++++++++
	/** Get the amount of a certain card the player has chosen to use from an amber. Returns -1 on failure. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Amber Card Choice")
	int NumChosenOfCardFromAmber(FName amber_name, int card_index);

	/** Turn three integer values -- the amount of each card option the player has taken - and encode it into a byte. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Amber Card Choice")
	uint8 EncodeAmberCardChoices(int val0, int val1, int val2);

	/** Find an amber's index in the AmberCardChoice array. Returns -1 if not found. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Amber Card Choice")
	int FindAmberInChoiceArray(FName amber_name);


	// +++++++++++++++++++++++ GET INV INFO AS INV ITEM +++++++++++++++++++++++
	/** Returns the arrays of equipped items, as references. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Get Info as Inv Item")
	void GetAllEquipped(TArray<FInvItem>& Ambers, TArray<FInvItem>& Companions, TArray<FInvItem>& Weapon);

	/** Returns the arrays of unlocked (excluding equipped) items, as references. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Get Info as Inv Item")
	void GetAllUnlocked(TArray<FInvItem>& Ambers, TArray<FInvItem>& Companions, TArray<FInvItem>& Weapon);

	// +++++++++++++++++++++++ GET INV INFO AS CARDS +++++++++++++++++++++++
	/** Returns an array of all of the cards the given amber will give to the player. Does NOT care whether the amber is currently equipped or not. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Get Info as Cards")
	TArray<FCard> GetCardArrayOfAmber(FInvItem amber);

	/** Returns an array of all of the cards the given weapon will give to the player. Does NOT care whether the weapon is currently equipped or not. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Get Info as Cards")
	TArray<FCard> GetCardArrayOfWeapon(FInvItem weapon);

	/** Returns an array of all of the cards the currently equipped items will give to the player. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Get Info as Cards")
	TArray<FCard> GetFullLoadout();

	// +++++++++++++++++++++++ ITEM MANIP +++++++++++++++++++++++
	/** Unlocks a new item for the player. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Item Manip")
	void UnlockItem(const FInvItem item);

	/** Equips an item that is ALREADY UNLOCKED to the player, by the item itself. If force_equip is false, fails out if there is no empty slot available. If force_equip is true, equips into equip_slot, which is 0 by default. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Item Manip", meta=(ReturnDisplayName = "equipped"))
	bool EquipItem_Item(FInvItem item, bool force_equip = false, int equip_slot = 0);

	/** Equips an item that is ALREADY UNLOCKED to the player, by it's index in the unlocks array. If force_equip is false, fails out if there is no empty slot available. If force_equip is true, equips into equip_slot, which is 0 by default. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Item Manip", meta=(ReturnDisplayName = "equipped"))
	bool EquipItem_Index(E_itemType type, int index, bool force_equip = false, int equip_slot = 0);

	/** Unequips an item that is CURRENTLY EQUIPPED to the player, by the item itself. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Item Manip")
	void UnequipItem_Item(FInvItem item);

	/** Unequips an item that is CURRENTLY EQUIPPED to the player, by its index in the equipped array. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Item Manip")
	void UnequipItem_Index(E_itemType type, int index);

	// +++++++++++++++++++++++ OPEN/CLOSE +++++++++++++++++++++++
	/** Opens the Inventory. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Open/Close")
	void OpenInventory();

	/** Closes the Inventory. */
	UFUNCTION(BlueprintCallable, Category = "Inventory|Open/Close")
	void CloseInventory();

	private:
	// +++++++++++++++++++++++ HELPERS +++++++++++++++++++++++
	/** Tries to find an empty slot in the given array. If none is found, returns -1. */
	int FindFirstEmptySpace(TArray<FInvItem> array);

	/** Gets the data of a given item from its corresponding data table. */
	FGenericItem* GetItemData(FInvItem item);

	/** Gets the data table of a given item type. Returns nullptr on failure. */
	TObjectPtr<UDataTable> GetDTOfItemType(E_itemType type);

	/** Gets the unlocked or equipped array of a given type. Returns nullptr on failure. */
	TArray<FInvItem>* GetArray(E_itemType type, bool equips);

	/** Swaps the given item out of the array it's in (specified by the bool equipping), swapping it with either an empty slot or a given index. */
	bool SwapItems(bool equipping, E_itemType type, int move_from_index, bool force = false, int slot_into = 0);
};
