# HL2 Rebalanced SourceCode
This is the Github repository for the SourceCode of the mod.          
The HL2R Sourcemod can be found [here](https://www.moddb.com/mods/half-life-2-rebalanced).

# Build Instructions:
HL2R is setup to work with the 2022 version of Visual Studios via the help of [this](https://developer.valvesoftware.com/wiki/Compiling_under_VS2022) guide and will not work with the 2013 version.

Also, HL2R Exposes the VPC macro "OUTBINDIR" to the lower level client/server base VPC's so that they can automatically appear in a steam-mounted HL2R Sourcemod. Make sure the path is valid before building by changing it to wherever the Sourcemod is located.

# Terms of Use:
I'm fine with just about anybody using my code, or basing their mod off of mine. I can't guarantee  it's all well-written or works flawlessly. But if you find any parts of it useful, then by all means you can copy/use it however you'd like. All I ask is that I'm credited in some form.

If you need to discuss something with me about HL2R my Discord ID is: milkman67


## On AI
As of the time of writing this, I rebuilt a function in the campaign launcher code, and HL2R is now entirely AI free.
I explain more in the comment above here: [here](https://github.com/Milkman68/HL2-RebalanceMod/blob/main/sp/src/game/shared/hl2r/hl2r_campaign_manager.cpp#L746)


               
## ============SOURCE 1 SDK LICENSE============

Source SDK Copyright(c) Valve Corp.  

THIS DOCUMENT DESCRIBES A CONTRACT BETWEEN YOU AND VALVE 
CORPORATION ("Valve").  PLEASE READ IT BEFORE DOWNLOADING OR USING 
THE SOURCE ENGINE SDK ("SDK"). BY DOWNLOADING AND/OR USING THE 
SOURCE ENGINE SDK YOU ACCEPT THIS LICENSE. IF YOU DO NOT AGREE TO 
THE TERMS OF THIS LICENSE PLEASE DON’T DOWNLOAD OR USE THE SDK.  

  You may, free of charge, download and use the SDK to develop a modified Valve game 
running on the Source engine.  You may distribute your modified Valve game in source and 
object code form, but only for free. Terms of use for Valve games are found in the Steam 
Subscriber Agreement located here: http://store.steampowered.com/subscriber_agreement/ 

  You may copy, modify, and distribute the SDK and any modifications you make to the 
SDK in source and object code form, but only for free.  Any distribution of this SDK must 
include this LICENSE file and thirdpartylegalnotices.txt.  
 
  Any distribution of the SDK or a substantial portion of the SDK must include the above 
copyright notice and the following: 

    DISCLAIMER OF WARRANTIES.  THE SOURCE SDK AND ANY 
    OTHER MATERIAL DOWNLOADED BY LICENSEE IS PROVIDED 
    "AS IS".  VALVE AND ITS SUPPLIERS DISCLAIM ALL 
    WARRANTIES WITH RESPECT TO THE SDK, EITHER EXPRESS 
    OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, IMPLIED 
    WARRANTIES OF MERCHANTABILITY, NON-INFRINGEMENT, 
    TITLE AND FITNESS FOR A PARTICULAR PURPOSE.  

    LIMITATION OF LIABILITY.  IN NO EVENT SHALL VALVE OR 
    ITS SUPPLIERS BE LIABLE FOR ANY SPECIAL, INCIDENTAL, 
    INDIRECT, OR CONSEQUENTIAL DAMAGES WHATSOEVER 
    (INCLUDING, WITHOUT LIMITATION, DAMAGES FOR LOSS OF 
    BUSINESS PROFITS, BUSINESS INTERRUPTION, LOSS OF 
    BUSINESS INFORMATION, OR ANY OTHER PECUNIARY LOSS) 
    ARISING OUT OF THE USE OF OR INABILITY TO USE THE 
    ENGINE AND/OR THE SDK, EVEN IF VALVE HAS BEEN 
    ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.  
 
       
If you would like to use the SDK for a commercial purpose, please contact Valve at 
sourceengine@valvesoftware.com.
