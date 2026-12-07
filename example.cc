#include <iostream>
#include <G4RunManager.hh>
#include <G4UIExecutive.hh>
#include <G4VisManager.hh>
#include <G4VisExecutive.hh>
#include <G4UImanager.hh>

#include <RETDetectorConstruction.hh>
#include <RETPhysicsList.hh>
#include <RETPrimaryGeneratorAction.hh> // Include your generator action
#include <action.hh>
int main(int argc, char** argv)
{
    // Run manager setup
    G4RunManager* runManager = new G4RunManager;

    // Set up detector and physics list
    RETDetectorConstruction* detector = new RETDetectorConstruction;
    runManager->SetUserInitialization(detector);

    G4VUserPhysicsList* physics = new RETPhysicsList;
    runManager->SetUserInitialization(physics);
    runManager->SetUserInitialization(new MyActionInitialization());
    runManager->Initialize();

    // Initialize the primary generator action


    // Visualization manager setup
    G4UIExecutive* ui = new G4UIExecutive(argc, argv);
    G4VisManager* visManager = new G4VisExecutive();
    visManager->Initialize();

    // UI manager commands for visualization
    G4UImanager* UI = G4UImanager::GetUIpointer();
    UI->ApplyCommand("/vis/open OGL"); // Open OpenGL viewer
    UI->ApplyCommand("/vis/drawVolume"); // Draw detector volume
    UI->ApplyCommand("/vis/viewer/set/autoRefresh true");
    
    UI->ApplyCommand("/vis/scene/add/trajectories smooth");
    // Customize trajectory visualization
    /*UI->ApplyCommand("/vis/scene/add/trajectories smooth");
    UI->ApplyCommand("/vis/modeling/trajectories/drawByParticleID-0/set mu+ yellow"); // Set mu+ tracks to yellow
    UI->ApplyCommand("/vis/modeling/trajectories/drawByParticleID-0/set mu- yellow"); // Set mu- tracks to yellow
    UI->ApplyCommand("/vis/modeling/trajectories/drawByParticleID-0/set e- green");    // Set e- tracks to green
    UI->ApplyCommand("/vis/modeling/trajectories/drawByParticleID-0/set e+ green");    // Set e+ tracks to green
    UI->ApplyCommand("/vis/modeling/trajectories/drawByParticleID-0/set gamma blue");  // Set gamma tracks to blue*/

    // Optional: set viewpoint and zoom level
    UI->ApplyCommand("/vis/viewer/set/viewpointThetaPhi 90 180");  // Side view

    // Start UI session
    ui->SessionStart();

    // Cleanup
    delete visManager;
    delete runManager;

    return 0;
}

