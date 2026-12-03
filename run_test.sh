#!/bin/bash

# Define all arguments in an array
# Each argument is a separate element
ARGS=(
    "CSCEventDisplay.py"
    "mc=false"
    "l1=true"
    "l1GEM=false"
    "run3=true"
    "unpack=true"
    "unpackGEM=false"
    "runCCLUTOTMB=true"
    "runME11ILT=true"
    "saveEdmOutput=false"
    "doGEMCSC=false"
    "doGEMDisplay=true"           # false: no GE1/1 plots (emulation unchanged)
    "addRecHits=false"            # true: run CSC local reco, show rechits + segments (data only)
    "overlayRecHits=true"         # with addRecHits: false = rechits on page 2 of the pdf
    "addRecoMuons=false"          # with addRecHits (data): true = run RAW->RECO, global muon per segment in the table (slow)
    "plotDataStubBorders=true"    # with drawEmulStubs=true: false = no dashed data-stub outlines
    "drawEmulStubs=false"         # with l1=true: true = emulator stubs as boxes (default: data boxes)
    "useRemadeCLCTBX=false"       # data: true = Data table also shows the remade CLCT bx (re-bx)
    # "inputFiles=file:/eos/cms/store/group/upgrade/GEMCSC_Trigger_PhaseII/Phase2Spring24_DYtoLL50_00d881de-dccf-4232-b4a7-39083949f5fd.root"
    "inputFiles=file:/eos/cms/store/data/Run2026D/Muon0/RAW/v1/000/403/775/00001/d2fef35b-ee86-4a98-87db-6d2786bd8e40.root"
    # "inputFiles=file:/eos/cms/store/data/Run2026D/Muon0/RAW-RECO/ZMu-PromptReco-v1/000/403/567/00000/0766bd68-6506-422c-80af-d7ad017dbe07.root"
    # "inputFiles=file:/eos/user/p/pflanaga/cmssw_clean/CMSSW_16_1_0/src/L1Trigger/CSCTriggerPrimitives/test/lcts2.root"
    "plotdir=/eos/user/a/abolshov/GEMCSC/patrick_plot"
    "eventListFile=file_lists/test_event.txt"
)
# ARGS=(
#     "CSCEventDisplay.py"
#     "mc=true"
#     "l1=true"
#     "l1GEM=false"
#     "run3=true"
#     "unpack=false"
#     "unpackGEM=false"
#     "runCCLUTOTMB=true"
#     "runME11ILT=true"
#     "saveEdmOutput=false"
#     "doGEMCSC=true"
#     "inputFiles=file:/eos/user/a/abolshov/GEMCSC/SingleMuonGun/pt99to101/step2_DIGIRAW_job0.root"
#     "plotdir=/eos/user/a/abolshov/GEMCSC/json_injection_validation_no_emulation/"
#     "eventListFile=file_lists/json_events.txt"
# )

# Execute cmsRun with the arguments
# The "${ARGS[@]}" syntax expands the array correctly
cmsRun "${ARGS[@]}"