# Basic LHC Collimator Residual Dose Simulation

![LHC Collimator Dose Heatmap](Heatmap.png)
> Heatmap displaying residual dose in mSv for a 1 hour exposure time. Region in dashed red circle is the water phantom.

## Overview
Basic Geant4 simulation to model the residual radiation field of an activated LHC tertiary collimator (TCT) during hypothetical maintenance work.

The simulation models the activity of a hypothetical, purely W-187 decaying TCT, producing solely 0.6MeV gammas isotropically throughout their volume.

A water phantom (20cm radius, 90cm tall) mimicing a torso is placed 1m away from the beamline to calculate dosage statistics an engineer may experience ~4hrs after beam dump, with the exposure time initially set to 1hr.

## Geometry
* **Collimator Geometry:** Twin rectangular tungsten jaws (8cm x 6cm x 100cm) separated by a 4cm gap, symmetric around the beamline.
* **Primary Generator:** Isotropic 0.6 MeV gammas uniformly randomly distributed within the internal volume of the two jaws.
* **Physics List:** `G4EmStandardPhysics_option4` high accuracy gamma tracking, may change in future but carried over from PET analysis
* **Data Collection:** Uses Geant4's scoring meshes and is not associated with any stepping or event action, allowing for easily setup and editing in the heatmap.mac or any other run macros and any ROOT plotting macros

## Outputs
Running the simulation and subsequent ROOT macros will generate the following data and visualisations:
* **Raw Scoring Data:** Geant4 outputs the localised dose data into a text file (e.g., `LS3_Heatmap.txt` or `LS3_Heatmap_3D.txt`).
* **Dosimetry Statistics:** Calculated **Mean** and **Maximum** integrated residual dose (in mSv) interacting directly with the engineer phantom to the terminal.
* **Heatmap:** Generates visual `Heatmap.png` representation of the residual radiation field through the room.
* **Dose Distribution:** Generates `DoseDist.png`, a 1D histogram detailing the frequency and spread of radiation doses across the simulated area.
