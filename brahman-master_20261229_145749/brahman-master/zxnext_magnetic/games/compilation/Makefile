################################################################################
# Stefan Bylund 2020
#
# Makefile for building the Magnetic Scrolls Compilation for Sinclair
# ZX Spectrum Next.
#
# Example: make clean all
################################################################################

GAMES := magnetic

SPUI := resources/SPUI-0.4.2.zip

CP := cp -r

MV := mv

MKDIR := mkdir -p

RM := rm -rf

UNZIP := unzip -q

ZIP := zip -r -q

all: games games_boot

.PHONY: games
games:
	$(RM) tmp
	$(MKDIR) tmp/$(GAMES)
	$(UNZIP) ../pawn/build/pawn.zip -d tmp/$(GAMES)
	$(UNZIP) ../guild/build/guild.zip -d tmp/$(GAMES)
	$(UNZIP) ../jinxter/build/jinxter.zip -d tmp/$(GAMES)
	$(UNZIP) ../corrupt/build/corrupt.zip -d tmp/$(GAMES)
	$(UNZIP) ../fish/build/fish.zip -d tmp/$(GAMES)
	$(UNZIP) ../myth/build/myth.zip -d tmp/$(GAMES)
	$(UNZIP) ../wonder/build/wonder.zip -d tmp/$(GAMES)
	$(CP) resources/run.gde tmp/$(GAMES)
	$(CP) resources/run.bas tmp/$(GAMES)
	$(CP) resources/menu.ini tmp/$(GAMES)
	$(MV) tmp/$(GAMES) tmp/$(GAMES).run
	$(RM) build/$(GAMES).zip
	cd tmp; $(ZIP) ../build/$(GAMES).zip $(GAMES).run
	$(RM) tmp

.PHONY: games_boot
games_boot:
	$(RM) tmp
	$(MKDIR) tmp/boot/dot/
	$(MKDIR) tmp/boot/nextzxos/
	$(UNZIP) $(SPUI) -d tmp
	$(CP) tmp/SPUI*/SPUI/dot/SPUI tmp/boot/dot/
	$(CP) resources/autoexec.bas tmp/boot/nextzxos/
	$(UNZIP) build/$(GAMES).zip -d tmp/boot
	$(RM) build/$(GAMES)-boot.zip
	cd tmp/boot; $(ZIP) ../../build/$(GAMES)-boot.zip .
	$(RM) tmp

clean:
	$(RM) tmp
