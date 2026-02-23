#include "DetectorConstruction.hh"
#include "G4RunManager.hh"
#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4RotationMatrix.hh"

G4VPhysicalVolume* DetectorConstruction::Construct() {
    G4NistManager* nist = G4NistManager::Instance();
    
    //Get materials
    G4Material* air = nist->FindOrBuildMaterial("G4_AIR");
    G4Material* tungsten = nist->FindOrBuildMaterial("G4_W");
    G4Material* water = nist->FindOrBuildMaterial("G4_WATER");
    G4Material* concrete = nist->FindOrBuildMaterial("G4_CONCRETE");

    // Create the World volume (Air box, 8m x 8m x 8m)
    G4Box* sWorld = new G4Box("World", 4*m, 4*m, 4*m);
    G4LogicalVolume* lWorld = new G4LogicalVolume(sWorld, air, "World");
    G4VPhysicalVolume* pWorld = new G4PVPlacement(0, G4ThreeVector(), lWorld, "World", 0, false, 0);

    // Tunnel Floor (0.5m thick concrete slab, 6m wide, 6m long)
    G4Box* sFloor = new G4Box("Floor", 3*m, 0.25*m, 3*m);
    G4LogicalVolume* lFloor = new G4LogicalVolume(sFloor, concrete, "Floor");
    // 1.5 meters below the beamline (z=0)
    new G4PVPlacement(0, G4ThreeVector(0, -1.5*m, 0), lFloor, "Floor", lWorld, false, 0);

    // Tunnel walls (0.5m thick concrete slabs, 6m x 6m)
    G4Box* sWall = new G4Box("Wall", 0.25*m, 3*m, 3*m);
    G4LogicalVolume* lWall = new G4LogicalVolume(sWall, concrete, "Wall");
    // Either side of the beamline at x = ±3.25m (0.5m thick, leaves 6m width for the tunnel)
    new G4PVPlacement(0, G4ThreeVector(-3.25*m, 0, 0), lWall, "LeftWall", lWorld, false, 0);
    new G4PVPlacement(0, G4ThreeVector(3.25*m, 0, 0), lWall, "RightWall", lWorld, false, 0);

    // Tunnel ceiling (0.5m thick concrete slab, 6m x 6m)
    G4Box* sCeiling = new G4Box("Ceiling", 3*m, 0.25*m, 3*m);
    G4LogicalVolume* lCeiling = new G4LogicalVolume(sCeiling, concrete, "Ceiling");
    // Place the center of the ceiling 1.5 meters above the beamline (z=0), so at y = +1.75m (0.5m thick, leaves 3m height for the tunnel)
    new G4PVPlacement(0, G4ThreeVector(0, 1.5*m, 0), lCeiling, "Ceiling", lWorld, false, 0);

    // Twin Jaw Collimator (Tungsten, 1m long, centered at the origin)
    // Each jaw: 8cm wide (X), 6cm deep (Y), 1m long (Z)
    G4Box* sJaw = new G4Box("Jaw", 4.0*cm, 3.0*cm, 50.0*cm);
    G4LogicalVolume* lJaw = new G4LogicalVolume(sJaw, tungsten, "JawLV");
    
    // Beam gap is 4cm wide
    // Left jaw (inner edge at -2cm, so center is at -6cm)
    new G4PVPlacement(0, G4ThreeVector(-6.0*cm, 0, 0), lJaw, "LeftJaw", lWorld, false, 0);
    
    // Right jaw (inner edge at +2cm, so center is at +6cm)
    new G4PVPlacement(0, G4ThreeVector(6.0*cm, 0, 0), lJaw, "RightJaw", lWorld, false, 1);

    // Engineer Water Phantom (Cylinder, 40cm diameter, 90cm length, standing 1m away from the collimator)
    G4Tubs* sPhantom = new G4Tubs("Phantom", 0., 20*cm, 45*cm, 0., 360*deg);
    G4LogicalVolume* lPhantom = new G4LogicalVolume(sPhantom, water, "Phantom");

    // Rotate the phantom to stand upright, aligning its length along the Y-axis
    G4RotationMatrix* rotatePhantom = new G4RotationMatrix();
    rotatePhantom->rotateX(90*deg);

    // Placed 1.0 meter away along the X-axis, standing upright
    new G4PVPlacement(rotatePhantom, G4ThreeVector(1.0*m, 0, 0), lPhantom, "Phantom", lWorld, false, 0, true);

    return pWorld;
}