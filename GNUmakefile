name := Phantom
G4TARGET := $(name)
G4EXLIB := true

ifndef G4INSTALL
  G4INSTALL = ../../..
endif

.PHONY: all
all: lib bin

include $(G4INSTALL)/config/binmake.gmk


#INC =-I/home/muon/G4Simu/CADMesh-1.1/install/include

cleanup:
	rm -f g4*.prim g4*.eps g4*.wrl
	rm -f .DAWN_* *~ src/*~ include/*~ macros/*~

########################### ROOT #################################

ifdef ROOTSYS
ifndef G4UI_USE_ROOT
  ROOTCPPFLAGS   = $(shell $(ROOTSYS)/bin/root-config --cflags)
  CPPFLAGS      += -DG4ANALYSIS_USE_ROOT $(ROOTCPPFLAGS) $(INC) 
  ROOTLIBS       = $(shell $(ROOTSYS)/bin/root-config --nonew --glibs)
  ROOTLIBS      := $(filter-out -lNew,$(ROOTLIBS))
  ROOTLIBS      += -lMinuit
  ROOTLIBS      += -lEG 
#  ROOTLIBS      += -lcadmesh
  LDLIBS        += $(ROOTLIBS) 
#  LDFLAGS       += -L/home/muon/G4Simu/CADMesh-1.1/install/lib
endif
endif
