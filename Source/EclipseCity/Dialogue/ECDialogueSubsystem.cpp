// Copyright Eclipse City Project. All Rights Reserved.

#include "Dialogue/ECDialogueSubsystem.h"

#include "NPC/ECNPCCharacter.h"
#include "NPC/ECNPCProfile.h"
#include "Story/ECStoryFlagsSubsystem.h"
#include "EclipseCity.h"

#include "GameFramework/PlayerController.h"

void UECDialogueSubsystem::RegisterDialogueTree(UECDialogueTree* Tree)
{
	if (Tree)
	{
		Trees.FindOrAdd(Tree->GetFName()) = Tree;
	}
}

bool UECDialogueSubsystem::StartConversation(AECNPCCharacter* NPC, APlayerController* Player)
{
	if (!NPC || !Player || bActive)
	{
		return false;
	}

	UECNPCProfile* Profile = NPC->ProfileAsset.LoadSynchronous();
	if (!Profile)
	{
		UE_LOG(LogECDialogue, Warning, TEXT("NPC has no profile; cannot start dialogue."));
		return false;
	}

	UECDialogueTree* Tree = Trees.FindRef(Profile->DialogueID);
	if (!Tree)
	{
		UE_LOG(LogECDialogue, Warning, TEXT("No dialogue tree registered for %s"), *Profile->DialogueID.ToString());
		return false;
	}

	ActiveTree = Tree;
	bActive = true;
	PresentNode(Tree->RootNodeID);
	return true;
}

void UECDialogueSubsystem::PresentNode(const FName& NodeID)
{
	if (!ActiveTree || NodeID == NAME_None)
	{
		bActive = false;
		OnDialogueEnded.Broadcast();
		return;
	}

	const FECDialogueNode* Node = ActiveTree->Nodes.Find(NodeID);
	if (!Node)
	{
		UE_LOG(LogECDialogue, Warning, TEXT("Missing dialogue node %s"), *NodeID.ToString());
		bActive = false;
		OnDialogueEnded.Broadcast();
		return;
	}

	CurrentNodeID = NodeID;
	OnDialogueLine.Broadcast(Node->SpeakerID, Node->Line, Node->Choices);
}

void UECDialogueSubsystem::SelectChoice(int32 ChoiceIndex)
{
	if (!bActive || !ActiveTree)
	{
		return;
	}
	const FECDialogueNode* Node = ActiveTree->Nodes.Find(CurrentNodeID);
	if (!Node)
	{
		return;
	}
	if (!Node->Choices.IsValidIndex(ChoiceIndex))
	{
		// No valid choice: just continue if possible.
		PresentNode(Node->ContinueNodeID);
		return;
	}

	const FECDialogueChoice& Choice = Node->Choices[ChoiceIndex];

	// Commit the narrative consequence of the choice (§12.6).
	if (Choice.ResultFlag.IsValid())
	{
		if (UEC_StoryFlagsSubsystem* Flags = GetGameInstance()->GetSubsystem<UEC_StoryFlagsSubsystem>())
		{
			Flags->SetFlag(Choice.ResultFlag);
		}
	}

	PresentNode(Choice.NextNodeID);
}
