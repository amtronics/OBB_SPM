/*
 * Created Date: Monday, May 11th 2020, 11:16:18 am
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified: Tue May 12 2020
 * Modified By: Amin Gholamzadeh
 * -----
 * Copyright (c) 2020 Omnicom Balfour Beatty
 * 
 * Balfour Beatty 2020 - All rights reserved
 * -----
 * HISTORY:
 * Date      	By	Comments
 * ----------	---	----------------------------------------------------------
 */






#include "dot_util.h"
#include "RadioEvent.h"
#include "configure.h"

mDot* dot = NULL;
Serial pc (USBTX, USBRX, 9600);


// main() runs in its own thread in the OS
int main()
{
    // Custom event handler for automatically displaying RX data
    RadioEvent events;

    //TODO: do! 
    configure_initialise ();    
    mts::MTSLog::setLogLevel(mts::MTSLog::NONE_LEVEL);

    lora::ChannelPlan* plan = new lora::ChannelPlan_EU868();
    dot = mDot::getInstance(plan);

    // attach the custom events handler
    dot->setEvents(&events);

    if (!dot->getStandbyFlag() && !dot->getPreserveSession()) {
        lora_initialise();
        display_config();
    }

    while (true) {


        // join network if not joined
        if (!dot->getNetworkJoinStatus()) {
            join_network();
        }


        // ONLY ONE of the three functions below should be uncommented depending on the desired wakeup method
        //sleep_wake_rtc_only(deep_sleep);
        //sleep_wake_interrupt_only(deep_sleep);
        //sleep_wake_rtc_or_interrupt(true);
    }

    return 0;
}