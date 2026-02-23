#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
#include <cmath>
#include "TH2D.h"
#include "TH1F.h"
#include "TCanvas.h"
#include "TStyle.h"
#include "TLatex.h"
#include "TEllipse.h"

void plot_dose() {
    gStyle->SetPalette(kBird); 
    gStyle->SetOptStat(0);        

    // Boundaries
    double xMin = -400.0, xMax = 400.0;
    double zMin = -400.0, zMax = 400.0;
    
    // Source activity, exposure time, and normalisation
    double activity_Bq = 40e9; // 40 GBq, literature shows residual dose rates of ~1 to 10 mSv/h at a 1-meter working distance approximated from a heavily activated TCT, 4hrs after a standard beam dump. Comes out to ~40 GBq
    double exposure_time_s = 3600.0; // 1 hour maintenance window
    double n_simulated_primaries = 5000000.0; // 5 million events
    double minDose = 0.0; // make the empty background transparent in log scale
    
    // Initialise bins
    int max_ix = 0, max_iz = 0;
    std::ifstream infile("LS3_Heatmap.txt");
    if (!infile.is_open()) {
        std::cerr << "Error: Could not open LS3_Heatmap.txt" << std::endl;
        return;
    }

    // Find max dose and bin indices
    std::string line;
    double maxDose = 0.0;
    while (std::getline(infile, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::replace(line.begin(), line.end(), ',', ' ');
        int ix, iy, iz; double dose;
        std::istringstream iss(line);
        if (iss >> ix >> iy >> iz >> dose) {
            if (ix > max_ix) max_ix = ix;
            if (iz > max_iz) max_iz = iz;
            if (dose > maxDose) maxDose = dose;
        }
    }

    // Dosage map hist
    TH2D *hDose = new TH2D("hDose", "Activated W Collimator Residual Dose Map;Z [cm];X [cm];Dose [mSv]", max_iz + 1, zMin, zMax, max_ix + 1, xMin, xMax);

    infile.clear();
    infile.seekg(0); // Reset file to beginning for second pass

    // Fill hist with correctly normalised dose values
    while (std::getline(infile, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::replace(line.begin(), line.end(), ',', ' ');
        int ix, iy, iz; double dose;
        std::istringstream iss(line);
        if (iss >> ix >> iy >> iz >> dose) {
            double scaled_dose = (dose / n_simulated_primaries) * activity_Bq * exposure_time_s * 1000.0; // mSv
            hDose->SetBinContent(iz + 1, ix + 1, (scaled_dose > 0) ? scaled_dose : minDose);
        }
    }
    infile.close();

    // Water phantom geometry
    double phantom_x = 100.0;
    double phantom_z = 0.0;
    double phantom_r = 20.0;
    
    double sum_phantom = 0.0; // initialise sum for mean dose calculation
    double max_phantom = -1e20; // initialise max with a very small number to ensure any real dose will be larger
    int count_phantom = 0; // initialise counts in phantom region for mean dose calculation

    for (int iz = 1; iz <= max_iz + 1; ++iz) {
        double z = zMin + (zMax - zMin) * (iz - 1) / max_iz;
        for (int ix = 1; ix <= max_ix + 1; ++ix) {
            double x = xMin + (xMax - xMin) * (ix - 1) / max_ix;
            double val = hDose->GetBinContent(iz, ix);
            
            // Check if this bins coordinate falls inside the phantom cylinder
            if ((std::pow(x - phantom_x, 2) + std::pow(z - phantom_z, 2)) <= std::pow(phantom_r, 2)) {
                if (val > 0 && val != minDose) {
                    sum_phantom += val;
                    ++count_phantom;
                    if (val > max_phantom) max_phantom = val;
                }
            }
        }
    }

    std::cout << "\n Water phantom dosage stats:" << std::endl;
    if (count_phantom > 0) {
        std::cout << "Mean dose: " << (sum_phantom / count_phantom) << " mSv/hr" << std::endl;
        std::cout << "Max dose: " << max_phantom << " mSv/hr" << std::endl;
    } else {
        std::cout << "No dose recorded in phantom." << std::endl;
    }
    
    // Plotting
    // 2D Heatmap
    TCanvas *c1 = new TCanvas("c1", "Dose Map", 1000, 900);
    c1->SetLogz();
    c1->SetRightMargin(0.15); 
    

    hDose->Draw("COLZ");

    // Water phantom outline
    // Note: viewing X-Z plane, so phantom center is at (phantom_z, phantom_x) in (Z,X) coordinates, so need to put phantom_z as x_center and phantom_x as y_center
    TEllipse *engineer_outline = new TEllipse(phantom_z, phantom_x, phantom_r, phantom_r);
    engineer_outline->SetFillStyle(0);
    engineer_outline->SetLineColor(kRed);
    engineer_outline->SetLineWidth(3);
    engineer_outline->SetLineStyle(2);
    engineer_outline->Draw("SAME"); // Forces it to draw on top of the heatmap

    c1->SaveAs("Heatmap.png");

    // Dose distribution hist
    int nBinsDose = 250; 
    TH1F *hDoseDist = new TH1F("hDoseDist", "Bin Dose Distribution;Dose [mSv];Counts", nBinsDose, 0, 150.0);
    for (int iz = 1; iz <= max_iz + 1; ++iz) {
        for (int ix = 1; ix <= max_ix + 1; ++ix) {
            double val = hDose->GetBinContent(iz, ix);
            if (val > 0 && val != minDose) {
                hDoseDist->Fill(val);
            }
        }
    }
    
    TCanvas *c2 = new TCanvas("c2", "Dose Distribution", 800, 600);
    c2->SetLogy(); 
    hDoseDist->SetLineColor(kBlue);
    hDoseDist->SetFillColorAlpha(kBlue, 0.3); 
    hDoseDist->Draw();
    c2->SaveAs("DoseDist.png");
}