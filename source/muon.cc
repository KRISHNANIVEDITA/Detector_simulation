#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include <G4RunManager.hh>
#include <G4UIExecutive.hh>
#include <G4VisManager.hh>
#include <G4VisExecutive.hh>
#include <G4RunManager.hh>

#include "RETDetectorConstruction.hh"
#include "RETPhysicsList.hh"
#include "RETPrimaryGeneratorAction.hh"

#include "RETRunAction.hh"
#include "RETEventAction.hh"
#include "RETSteppingAction.hh"

#include <iostream>
#include <fstream>
#include <string>
#include "action.hh"
using namespace std;

int main(int argc,char** argv)
{
	G4RunManager* runManager = new G4RunManager;
	RETDetectorConstruction* detector = new RETDetectorConstruction;
	runManager->SetUserInitialization(detector);
	G4VUserPhysicsList* physics = new RETPhysicsList;
	runManager->SetUserInitialization(physics);
	cout << "1" << endl;
	
	cout << "2" << endl;
	
	RETPrimaryGeneratorAction* gen_action = new RETPrimaryGeneratorAction();
	runManager->SetUserAction(gen_action);

	RETRunAction*   run;
	RETEventAction* event;
	runManager->SetUserAction(run = new RETRunAction(detector,gen_action)); 
	runManager->SetUserAction(event = new RETEventAction());
	runManager->SetUserAction(new RETSteppingAction(run, event));
   	runManager->Initialize();
	// Initial setup (only done once)
	double Deposit  = 0;
	// For each particle configuration
	   // Open the text file
    	std::ifstream infile("muons.txt");
    	std::string line;
	    // Open the output file to write muon properties and deposited energy
    	std::ofstream outputFile("muon_output.txt", std::ios::out);
	if (!outputFile.is_open()) {
	std::cerr << "Error: Could not open output file." << std::endl;
	return -1;
    }
    	// Read each line from the file
    	while (std::getline(infile, line)) {
		std::istringstream iss(line);
		std::string particleName;
		double x, y, energyGeV;

		// Extract values from the line
		iss >> particleName >> x >> y >> energyGeV;
		
		 // Retrieve the particle definition from the particle table
		G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
		G4ParticleDefinition* particleDef = particleTable->FindParticle(particleName);

		// Check if particle definition is found
		if (particleDef != nullptr) {
		    // Set the particle properties and generate the event
		    gen_action->SetNewParticle(particleName, x, y, energyGeV * GeV);  // Convert energy to GeV
		    runManager->BeamOn(1);
		    Deposit = (event->GetEnergyDeposit());
            std::cout << "Energy set to: " << Deposit / GeV << " GeV (" << Deposit / MeV << " MeV)" << std::endl;
			std::cout<<"deposited energy: ******************************************************************************* "<<Deposit; 
			 // Output the particle properties and deposited energy to the file
            		outputFile << particleName << " " << x << " " << y << " "<< energyGeV << " "<< Deposit << " " << std::endl;
		} else {
		    std::cerr << "Error: Particle '" << particleName << "' not found in the particle table." << std::endl;
		}
	    }

	
	/*gen_action->SetNewParticle("mu+", 0.75, 0.0, 4*GeV);
	runManager->BeamOn(1);
	Deposit = (event->GetEnergyDeposit());
	std::cout<<"deposited energy: ******************************************************************************* "<<Deposit; 
	gen_action->SetNewParticle("mu-", -0.75, 0.0, 5*GeV);
	runManager->BeamOn(1);
	Deposit = (event->GetEnergyDeposit());
	std::cout<<"deposited energy: ******************************************************************************* "<<Deposit; 
	gen_action->SetNewParticle("mu+", 0.90, 0.0, 4*GeV);
	runManager->BeamOn(1);
	Deposit = (event->GetEnergyDeposit());
	std::cout<<"deposited energy: ******************************************************************************* "<<Deposit; 
	gen_action->SetNewParticle("mu-", 0.75, 0.0, 4*GeV);
	runManager->BeamOn(1);
	Deposit = (event->GetEnergyDeposit());
	std::cout<<"deposited energy: ******************************************************************************* "<<Deposit;*/ 
	G4UImanager* UI = G4UImanager::GetUIpointer();
	UI->ApplyCommand("/control/verbose 0");
	UI->ApplyCommand("/run/verbose 0"); 
	UI->ApplyCommand("/event/verbose 0"); 
	UI->ApplyCommand("/tracking/verbose 0");
	UI->ApplyCommand("/process/verbose 0");
	//UI->ApplyCommand("/run/beamOn 1");  // Run 10 events
	G4UIExecutive* ui = new G4UIExecutive(argc,argv);
	
	// Visualization manager setup
	/*G4VisManager* visManager = new G4VisExecutive();
	
	visManager->Initialize();
   		

	// Enable OpenGL visualization
	UI->ApplyCommand("/vis/open OGL"); 
	UI->ApplyCommand("/vis/drawVolume"); // Draw detector volume
	UI->ApplyCommand("/vis/scene/add/trajectories smooth");  // Add all trajectories to the scene
	// Set trajectory styles
	UI->ApplyCommand("/vis/modeling/trajectories/drawByParticleID-1/set mu- yellow");  // Muon negative color
	UI->ApplyCommand("/vis/modeling/trajectories/drawByParticleID1/set mu+ green");    // Muon positive color*/

	
        
        ui->SessionStart();

    // Cleanup
    //delete visManager;
    delete runManager;

    return 0;
}

	
