#include "RETSteppingAction.hh"
#include "RETRunAction.hh"
#include "RETEventAction.hh"


#include "G4SteppingManager.hh"
#include "G4VProcess.hh"
#include "RETDetectorConstruction.hh"
#include "G4VUserDetectorConstruction.hh"
#include "G4ThreeVector.hh"
#include "globals.hh"


RETSteppingAction::RETSteppingAction(RETRunAction* run, RETEventAction* event)
:runAction(run), eventAction(event)
{ }


void RETSteppingAction::UserSteppingAction(const G4Step* aStep)
{
   const G4VPhysicalVolume* prevolume = aStep->GetPreStepPoint()->GetPhysicalVolume();   
   G4double EdepStep = aStep->GetTotalEnergyDeposit();

	//G4double EnonIondepStep = aStep->GetNonIonizingEnergyDeposit();
   	G4String name = prevolume->GetName();
	if (name.find("scintphys_bar_") == 0 ) {
           //std::cout<<"hey I am here,sadly problem is somewhere else but i still love you and believe you can fixx this bby girl <3333 "; 				
	    runAction->AddEdep(EdepStep);
	    // runAction->AddnonIonEdep(EnonIondepStep);
	    eventAction->AddEdep(EdepStep);
	    // eventAction->AddnonIonEdep(EnonIondepStep);
	}


   }






