/*
  ==============================================================================

    Realfag.cpp
    Created: 14 Dec 2026 12:48:32pm
    Author:  Admin

  ==============================================================================
*/

#include "Realfag.h"

#include "domain/sspDomainData.h"
#include "domain/core/sspTimeline.h"
#include "domain/core/sspSharedVector.h"

#include "domain/elements/values/sspValues.h"
#include "domain/elements/conditionals/sspConditionals.h"
#include "domain/elements/strings/sspStrings.h"
#include "domain/elements/players/sspPlayers.h"
#include "domain/elements/inputs/sspInputs.h"

#include "domain/elements/streams/sspAudioStream.h"

#include "domain/core/sspPlayTask.h"
#include "domain/elements/messages/sspConditionalMsgList.h"

// If in an environment without support for input from external loggers, then comment this #define
//#define SUPPORT_INPUTS 1

namespace {
    std::string file_root = "C:/Realfag/";
}

void Realfag::buildContent(sspDomainData* domain)
{
    if (!domain) return;

    domain->clearContents();

    buildBasicContent(domain);
    buildInputContent(domain);
    buildUserInputContent(domain);

    buildTimelineHierarchy(domain);

    buildBlueLayer(domain);
    buildYellowLayer(domain);
    buildRedLayer(domain);
	buildNeonLayer(domain);

    buildStartList(domain);
	buildTriggerList(domain);
    buildUserOutput(domain);
}

void Realfag::buildBasicContent(sspDomainData* domain)
{
    auto bool_true = std::make_shared<sspBoolean>();
    bool_true->setName("true");
    bool_true->setValue(true);
    domain->getConditionals().push_back(bool_true);

    auto val = std::make_shared<sspBasicValue>();
    val->setName("0.0");
    val->setValue(0.0);
    domain->getValues().push_back(val);

    val.reset(new sspBasicValue());
    val->setName("1.0");
    val->setValue(1.0);
    domain->getValues().push_back(val);
}

void Realfag::buildInputContent(sspDomainData* domain)
{
    auto val = std::make_shared<sspBasicValue>();
    val->setName("Folk");
    val->setValue(1.0);
    domain->getValues().push_back(val);

#ifdef SUPPORT_INPUTS

    auto ai = std::make_shared<sspICPanalogInput>();
    ai->setName("Folk");
    domain->getInputs().push_back(ai);
    ai->setUpdateInterval(5.0);
    ai->setPort(1);
    ai->setChannel(3);
    ai->setAddress(2);
    ai->setValue(val);

#endif

    val.reset(new sspBasicValue());
    val->setName("Temperatur");
    val->setValue(1.0);
    domain->getValues().push_back(val);

#ifdef SUPPORT_INPUTS

    ai.reset(new sspICPanalogInput());
    ai->setName("Temperatur");
    domain->getInputs().push_back(ai);
    ai->setUpdateInterval(5.0);
    ai->setPort(1);
    ai->setChannel(0);
    ai->setAddress(2);
    ai->setValue(val);

#endif

    val.reset(new sspBasicValue());
    val->setName("Vindhastighet");
    val->setValue(1.0);
    domain->getValues().push_back(val);

#ifdef SUPPORT_INPUTS

    ai.reset(new sspICPanalogInput());
    ai->setName("Vindhastighet");
    domain->getInputs().push_back(ai);
    ai->setUpdateInterval(5.0);
    ai->setPort(1);
    ai->setChannel(1);
    ai->setAddress(2);
    ai->setValue(val);

#endif

    val.reset(new sspBasicValue());
    val->setName("Dagslys");
    val->setValue(1.0);
    domain->getValues().push_back(val);

#ifdef SUPPORT_INPUTS

    ai.reset(new sspICPanalogInput());
    ai->setName("Dagslys");
    domain->getInputs().push_back(ai);
    ai->setUpdateInterval(5.0);
    ai->setPort(1);
    ai->setChannel(2);
    ai->setAddress(2);
    ai->setValue(val);

#endif

    auto cond = std::make_shared<sspBoolean>();
    cond->setName("Regn");
    cond->setValue(false);
    domain->getConditionals().push_back(cond);

#ifdef SUPPORT_INPUTS

    auto di = std::make_shared<sspICPdigitalInput>();
    di->setName("Regn");
    domain->getInputs().push_back(di);
    di->setUpdateInterval(5.0);
    di->setPort(1);
    di->setChannel(0);
    di->setAddress(1);
    di->setConditional(cond);

#endif

}

void Realfag::buildUserInputContent(sspDomainData* domain)
{
    auto range = std::make_shared<sspValueRange>();
    range->setName("Master gain");
    range->setValue(1.0);
    range->setValueRange(0.0, 1.0);
    domain->getValues().push_back(range);
    domain->getInputValues().push_back(range);

    range.reset(new sspValueRange);
    range->setName("Blue gain");
    range->setValue(1.0);
    range->setValueRange(0.0, 1.0);
    domain->getValues().push_back(range);
    domain->getInputValues().push_back(range);

    range.reset(new sspValueRange);
    range->setName("Yellow gain");
    range->setValue(1.0);
    range->setValueRange(0.0, 1.0);
    domain->getValues().push_back(range);
    domain->getInputValues().push_back(range);

    range.reset(new sspValueRange);
    range->setName("Red gain");
    range->setValue(1.0);
    range->setValueRange(0.0, 1.0);
    domain->getValues().push_back(range);
    domain->getInputValues().push_back(range);
}

void Realfag::buildTimelineHierarchy(sspDomainData* domain)
{
    // Root timeline

	// Time factor based on Folk 
    //auto map = std::make_shared<sspLinearMap>();
    //map->setName("Global tetthet");
    //map->setInputRange(20, 0);  // Needs to be determined when hooked up
    //map->setOutputRange(0.75, 1.25);
    //map->setValue(domain->getValues()[2]);
    //domain->getValues().push_back(map);

    auto root = std::make_shared<sspTimeline>();
    root->setName("Root stream");
    root->setTimeFactor(domain->getValues()[2]); // Replace with "Global tetthet" when hooked up
    domain->getTimelines().push_back(root);

    sspWeakVector<sspTimeline> root_children;

    // Neon stream

    auto midi_stream = std::make_shared<sspStream>();
    midi_stream->setName("Neon stream");
    midi_stream->setTimeFactor(domain->getValues()[1]);
    midi_stream->setMaxTasks(10, 1);     // Should be no limit
    domain->getTimelines().push_back(midi_stream);
    root_children.push_back(midi_stream);

    // Blue layer audio stream
     
    sspWeakVector<sspValue> gain_factors;
    gain_factors.push_back(domain->getValues()[6]);
    gain_factors.push_back(domain->getValues()[7]);

    auto gain = std::make_shared<sspProductValue>();
    gain->setName("Blue volume");
    gain->setFactors(gain_factors);
    domain->getValues().push_back(gain);

    // Time factor based on Temperatur
    //map.reset(new sspLinearMap());
    //map->setName("Blue tetthet");
    //map->setInputRange(20, 0);
    //map->setOutputRange(0.75, 1.25);
    //map->setValue(domain->getValues()[3]);
    //domain->getValues().push_back(map);

    auto stream = std::make_shared<sspAudioStream>();
    stream->setName("Blue stream");
	stream->setTimeFactor(domain->getValues()[3]); // Replace with "Blue tetthet" when hooked up
    stream->setVolumeFactor(gain);
    stream->setMaxTasks(3, 1);
    domain->getTimelines().push_back(stream);
    root_children.push_back(stream);

    // Yellow layer audio stream

    gain_factors[1] = domain->getValues()[8];

    gain.reset(new sspProductValue);
    gain->setName("Yellow volume");
    gain->setFactors(gain_factors);
    domain->getValues().push_back(gain);

    // Time factor based on Vindhastighet
    //map.reset(new sspLinearMap());
    //map->setName("Yellow tetthet");
    //map->setInputRange(20, 0);
    //map->setOutputRange(0.75, 1.25);
    //map->setValue(domain->getValues()[4]);
    //domain->getValues().push_back(map);

    stream.reset(new sspAudioStream);
    stream->setName("Yellow stream");
	stream->setTimeFactor(domain->getValues()[4]); // Replace with "Yellow tetthet" when hooked up
    stream->setVolumeFactor(gain);
    stream->setMaxTasks(2, 1);
    domain->getTimelines().push_back(stream);
    root_children.push_back(stream);

    // Red layer audio stream

    gain_factors[1] = domain->getValues()[9];

    gain.reset(new sspProductValue);
    gain->setName("Red volume");
    gain->setFactors(gain_factors);
    domain->getValues().push_back(gain);

    // Time factor based on Dagslys
    //map.reset(new sspLinearMap());
    //map->setName("Red tetthet");
    //map->setInputRange(20, 0);
    //map->setOutputRange(0.75, 1.25);
    //map->setValue(domain->getValues()[5]);
    //domain->getValues().push_back(map);

    stream.reset(new sspAudioStream);
    stream->setName("Red stream");
	stream->setTimeFactor(domain->getValues()[5]); // Replace with "Red tetthet" when hooked up
    stream->setVolumeFactor(gain);
    stream->setMaxTasks(2, 1);
    domain->getTimelines().push_back(stream);
    root_children.push_back(stream);

    // Assign all streams to the root stream
    root->setChildren(root_children);
}

void Realfag::buildBlueLayer(sspDomainData* domain)
{
    // Common for all Blue layer players

    auto addr = std::make_shared<sspSimpleString>();
    addr->setString("/play/bass");
    addr->setName(addr->getString());
    domain->getStrings().push_back(addr);

    auto parent_str = std::make_shared<sspSimpleString>();
    parent_str->setString(file_root + "Lyder/Blue/");
    parent_str->setName(parent_str->getString());
    domain->getStrings().push_back(parent_str);

    auto val = std::make_shared<sspBasicValue>();
    val->setName("3.0");
    val->setValue(3.0);
    domain->getValues().push_back(val);

    auto room = std::make_shared<sspRandomValue>();
    val->setName("Room 1 - 3");
    room->setLow(domain->getValues()[1]);
    room->setHigh(val);
    room->setRandomInt(true);
    domain->getValues().push_back(room);

    sspWeakVector<sspValue> args;
    args.push_back(room);

    // Random repeat at 10 to 25 minutes
    auto start_time = std::make_shared<sspBasicValue>();
    start_time->setName("600");
    start_time->setValue(600);
    domain->getValues().push_back(start_time);

    auto end_time = std::make_shared<sspBasicValue>();
    end_time->setName("1500");
    end_time->setValue(1500);
    domain->getValues().push_back(end_time);

    auto random = std::make_shared<sspRandomValue>();
    random->setName("10 to 25 minutes");
    random->setLow(start_time);
    random->setHigh(end_time);
    domain->getValues().push_back(random);

    // Bellnoise

    auto file_str = std::make_shared<sspSimpleString>();
    file_str->setString("Bellnoise.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    sspWeakVector<sspString> concat_strings;
    concat_strings.push_back(parent_str);
    concat_strings.push_back(file_str);

    auto full_path = std::make_shared<sspConcatString>();
    full_path->setName("Bellnoise path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    auto file = std::make_shared<sspFileString>();
    file->setName("Bellnoise file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    auto player = std::make_shared<sspOSCPlayer>();
    player->setName("Bellnoise");
    player->setAddress(addr);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    auto task = std::make_shared<sspPlayTask>();
    task->setName("Bellnoise");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    auto msg_recv = std::make_unique<sspMessageWithReceiver>();
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(random);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);

    auto msglist = std::make_shared<sspMessageList>();
    msglist->add(std::move(msg_recv));

    auto cond_msg = std::make_shared<sspConditionalMsgList>();
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);

    // Drypping1

    file_str.reset(new sspSimpleString);
    file_str->setString("Drypping1.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Drypping1 path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Drypping1 file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Drypping1");
    player->setAddress(addr);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Drypping1");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(random);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);


    // Klokker

    file_str.reset(new sspSimpleString);
    file_str->setString("Klokker.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Klokker path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Klokker file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Klokker");
    player->setAddress(addr);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Klokker");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(random);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);


    // Lokkerop

    file_str.reset(new sspSimpleString);
    file_str->setString("Lokkerop.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Lokkerop path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Lokkerop file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Lokkerop");
    player->setAddress(addr);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Lokkerop");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(random);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);


    // Sildring1

    file_str.reset(new sspSimpleString);
    file_str->setString("Sildring1.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Sildring1 path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Sildring1 file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Sildring1");
    player->setAddress(addr);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Sildring1");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(random);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);

    // Smalband1

    file_str.reset(new sspSimpleString);
    file_str->setString("Smalband1.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Smalband1 path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Smalband1 file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Smalband1");
    player->setAddress(addr);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Smalband1");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(random);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);
}


void Realfag::buildYellowLayer(sspDomainData* domain)
{
    // Common for all Yellow layer players

    // Speed factor (random for now)
    auto slow = std::make_shared<sspBasicValue>();
    slow->setName("0.85");
    slow->setValue(0.85);
    domain->getValues().push_back(slow);

    auto fast = std::make_shared<sspBasicValue>();
    fast->setName("1.15");
    fast->setValue(1.15);
    domain->getValues().push_back(fast);

    auto speed = std::make_shared<sspRandomValue>();
    speed->setName("Speed factor");
    speed->setLow(slow);
    speed->setHigh(fast);
    domain->getValues().push_back(speed);

    // Room selector (1 or 2)
    auto val = std::make_shared<sspBasicValue>();
    val->setName("2.0");
    val->setValue(2.0);
    domain->getValues().push_back(val);

    auto room = std::make_shared<sspRandomValue>();
    room->setName("Room 1-2");
    room->setLow(domain->getValues()[1]);
    room->setHigh(val);
    room->setRandomInt(true);
    domain->getValues().push_back(room);

    sspWeakVector<sspValue> args;
    args.push_back(speed);
    args.push_back(room);

    // Distribution selector
    auto addr1 = std::make_shared<sspSimpleString>();
    addr1->setString("/play/gangene");
    addr1->setName(addr1->getString());
    domain->getStrings().push_back(addr1);

    auto addr2 = std::make_shared<sspSimpleString>();
    addr2->setString("/play/rommene");
    addr2->setName(addr2->getString());
    domain->getStrings().push_back(addr2);

    auto addr3 = std::make_shared<sspSimpleString>();
    addr3->setString("/play/kafe");
    addr3->setName(addr3->getString());
    domain->getStrings().push_back(addr3);

    auto addr4 = std::make_shared<sspSimpleString>();
    addr4->setString("/play/veggen");
    addr4->setName(addr4->getString());
    domain->getStrings().push_back(addr4);

    sspWeakVector<sspString> addresses;
    addresses.push_back(addr2);
    addresses.push_back(addr3);
    addresses.push_back(addr4);

    sspWeakVector<sspValue> zeros;
    zeros.push_back(domain->getValues()[0]);
    zeros.push_back(domain->getValues()[0]);
    zeros.push_back(domain->getValues()[0]);

    auto big_room = std::make_shared<sspRandomString>();
    big_room->setName("Big room");
    big_room->setConstantWeights({ 2, 1, 1 });
    big_room->setWeights(zeros);
    big_room->setStrings(addresses);
    domain->getStrings().push_back(big_room);

    sspWeakVector<sspString> bigroom_addresses;
    bigroom_addresses.push_back(big_room);

    auto cond = std::make_shared<sspMinuteCompare>();
    cond->setName("Minute < 15");
    cond->setMinutes(15);
    cond->setRelationship(sspMinuteCompare::Relation::Before);
    domain->getConditionals().push_back(cond);

    sspWeakVector<sspConditional> conds;
    conds.push_back(cond);

	// Selected distribution based on minute within hour
    auto address_str = std::make_shared<sspConditionalString>();
    address_str->setName("Address before/after .15");
    address_str->setConditionals(conds);
    address_str->setStrings(bigroom_addresses);
    address_str->setDefaultString(addr1);
    domain->getStrings().push_back(address_str);

    auto parent_str = std::make_shared<sspSimpleString>();
    parent_str->setString(file_root + "Lyder/Yellow/");
    parent_str->setName(parent_str->getString());
    domain->getStrings().push_back(parent_str);

    // Hardkort

    auto file_str = std::make_shared<sspSimpleString>();
    file_str->setString("Hardkort05.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    sspWeakVector<sspString> concat_strings;
    concat_strings.push_back(parent_str);
    concat_strings.push_back(file_str);

    auto full_path = std::make_shared<sspConcatString>();
    full_path->setName("Hardkort path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    auto file = std::make_shared<sspFileString>();
    file->setName("Hardkort file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    auto player = std::make_shared<sspOSCPlayer>();
    player->setName("Hardkort");
    player->setAddress(address_str);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    auto task = std::make_shared<sspPlayTask>();
    task->setName("Hardkort");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    auto msg_recv = std::make_unique<sspMessageWithReceiver>();
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(domain->getValues()[17]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[3]);

    auto msglist = std::make_shared<sspMessageList>();
    msglist->add(std::move(msg_recv));

    auto cond_msg = std::make_shared<sspConditionalMsgList>();
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);

    // Jegerpling

    file_str.reset(new sspSimpleString);
    file_str->setString("Jegerpling15.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Jegerpling15 path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Jegerpling15 file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Jegerpling15");
    player->setAddress(address_str);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Jegerpling15");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(domain->getValues()[17]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[3]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);

    // Sintkort

    file_str.reset(new sspSimpleString);
    file_str->setString("Sintkort.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Sintkort path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Sintkort file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Sintkort");
    player->setAddress(address_str);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Sintkort");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(domain->getValues()[17]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[3]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);

    // Smalband2

    file_str.reset(new sspSimpleString);
    file_str->setString("Smalband2.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Smalband2 path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Smalband2 file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Smalband2");
    player->setAddress(address_str);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Smalband2");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(domain->getValues()[17]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[3]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);
}

void Realfag::buildRedLayer(sspDomainData* domain)
{
    // Common for all Red layer players

    sspWeakVector<sspValue> args;
    args.push_back(domain->getValues()[20]);
    args.push_back(domain->getValues()[22]);

    auto parent_str = std::make_shared<sspSimpleString>();
    parent_str->setString(file_root + "Lyder/Red/");
    parent_str->setName(parent_str->getString());
    domain->getStrings().push_back(parent_str);

    // Drypping2

    auto file_str = std::make_shared<sspSimpleString>();
    file_str->setString("Drypping2kl45.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    sspWeakVector<sspString> concat_strings;
    concat_strings.push_back(parent_str);
    concat_strings.push_back(file_str);

    auto full_path = std::make_shared<sspConcatString>();
    full_path->setName("Drypping2 path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    auto file = std::make_shared<sspFileString>();
    file->setName("Drypping2 file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    auto player = std::make_shared<sspOSCPlayer>();
    player->setName("Drypping2");
    player->setAddress(domain->getStrings()[25]);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    auto task = std::make_shared<sspPlayTask>();
    task->setName("Drypping2");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    auto msg_recv = std::make_unique<sspMessageWithReceiver>();
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(domain->getValues()[17]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[4]);

    auto msglist = std::make_shared<sspMessageList>();
    msglist->add(std::move(msg_recv));

    auto cond_msg = std::make_shared<sspConditionalMsgList>();
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);

    // Oererens

    file_str.reset(new sspSimpleString);
    file_str->setString("Oererens30.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Oererens30 path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Oererens30 file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Oererens30");
    player->setAddress(domain->getStrings()[25]);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Oererens30");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(domain->getValues()[17]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[4]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);

    // Sildring2

    file_str.reset(new sspSimpleString);
    file_str->setString("Sildring2kl15.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Sildring2kl15 path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Sildring2kl15 file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Sildring2kl15");
    player->setAddress(domain->getStrings()[25]);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Sildring2kl15");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(domain->getValues()[17]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[4]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);

    // Smaafugl

    file_str.reset(new sspSimpleString);
    file_str->setString("Smaafugl.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Smaafugl path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Smaafugl file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Smaafugl");
    player->setAddress(domain->getStrings()[25]);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Smaafugl");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(domain->getValues()[17]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[4]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);

    // Solstraale

    file_str.reset(new sspSimpleString);
    file_str->setString("Solstraale.wav");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString);
    full_path->setName("Solstraale path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    file.reset(new sspFileString);
    file->setName("Solstraale file");
    file->setPath(full_path);
    file->setAudioOnly(true);
    file->setRecursiveSearch(false);
    domain->getStrings().push_back(file);

    player.reset(new sspOSCPlayer);
    player->setName("Solstraale");
    player->setAddress(domain->getStrings()[25]);
    player->setPath(file);
    player->setArguments(args);
    domain->getPlayers().push_back(player);

    task.reset(new sspPlayTask);
    task->setName("Solstraale");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(player);
    task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(task);

    msg_recv.reset(new sspMessageWithReceiver);
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(task);
        msg.setTime(domain->getValues()[17]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[4]);

    msglist.reset(new sspMessageList);
    msglist->add(std::move(msg_recv));

    cond_msg.reset(new sspConditionalMsgList);
    cond_msg->add(domain->getConditionals()[0], msglist);

    task->setMessageList(sspPlayTask::Messages::Enter, cond_msg);
}

void Realfag::buildNeonLayer(sspDomainData* domain)
{
    // Common for all Neon layer players

    auto parent_str = std::make_shared<sspSimpleString>();
    parent_str->setString(file_root + "Events/");
    parent_str->setName(parent_str->getString());
    domain->getStrings().push_back(parent_str);

    auto file_str = std::make_shared<sspSimpleString>();
    file_str->setString("init-dimmer.evt");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    sspWeakVector<sspString> concat_strings;
    concat_strings.push_back(parent_str);
    concat_strings.push_back(file_str);

    auto full_path = std::make_shared<sspConcatString>();
    full_path->setName("Init-dimmer path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

	auto evt_player = std::make_shared<sspMidiEventPlayer>();   
	evt_player->setName("Init-dimmer");
	evt_player->setFilepath(full_path);
	domain->getPlayers().push_back(evt_player);

    auto task = std::make_shared<sspPlayTask>();
    task->setName("Init-dimmer");
    task->setCondition(domain->getConditionals()[0]);
    task->setVolumeFactor(domain->getValues()[1]);
    task->setPlayer(evt_player);
    task->setPriority(sspPlayTask::Priority::LoadAlways);
    domain->getPlaytasks().push_back(task);

    // Blue layer

    sspWeakVector<sspPlayer> blue_players;
    for (int i = 0; i < 6; ++i) {
        blue_players.push_back(domain->getPlayers()[i]);
    }

    auto is_playing = std::make_shared<sspIsPlaying>();
    is_playing->setName("Blue is playing");
    is_playing->setPlayers(blue_players);
    domain->getConditionals().push_back(is_playing);

    auto is_not_playing = std::make_shared<sspNot>();
    is_not_playing->setName("Blue is not playing");
    is_not_playing->setOperand(is_playing);
    domain->getConditionals().push_back(is_not_playing);

    // Blue on

    file_str.reset(new sspSimpleString());
    file_str->setString("blueOn.evt");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString());
    full_path->setName("Blue-on path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    evt_player.reset(new sspMidiEventPlayer());
    evt_player->setName("Blue-on");
    evt_player->setFilepath(full_path);
    domain->getPlayers().push_back(evt_player);

    auto on_task = std::make_shared<sspPlayTask>();
    on_task->setName("Blue-on");
    on_task->setCondition(domain->getConditionals()[0]);
    on_task->setVolumeFactor(domain->getValues()[1]);
    on_task->setPlayer(evt_player);
    on_task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(on_task);

    // Blue off

    file_str.reset(new sspSimpleString());
    file_str->setString("blueOff.evt");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString());
    full_path->setName("Blue-off path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    evt_player.reset(new sspMidiEventPlayer());
    evt_player->setName("Blue-off");
    evt_player->setFilepath(full_path);
    domain->getPlayers().push_back(evt_player);

    auto off_task = std::make_shared<sspPlayTask>();
    off_task->setName("Blue-off");
    off_task->setCondition(domain->getConditionals()[4]);
    off_task->setVolumeFactor(domain->getValues()[1]);
    off_task->setPlayer(evt_player);
    off_task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(off_task);

    // Add neon tasks to Blue play task events

    auto msg_recv = std::make_unique<sspMessageWithReceiver>();
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(on_task);
        msg.setTime(domain->getValues()[0]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[1]);

    auto msglist = std::make_shared<sspMessageList>();
    msglist->add(std::move(msg_recv));

    auto on_msg = std::make_shared<sspConditionalMsgList>();
    on_msg->add(domain->getConditionals()[0], msglist);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(off_task);
        msg.setTime(domain->getValues()[0]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[1]);

    msglist.reset(new sspMessageList());
    msglist->add(std::move(msg_recv));

    auto off_msg = std::make_shared<sspConditionalMsgList>();
    off_msg->add(domain->getConditionals()[4], msglist);

    for (int i = 0; i < 6; ++i) {
        auto& blue_task = domain->getPlaytasks()[i];
        blue_task->setMessageList(sspPlayTask::Messages::Start, on_msg);
        blue_task->setMessageList(sspPlayTask::Messages::End, off_msg);
    }

    // Yellow layer

    sspWeakVector<sspPlayer> yellow_players;
    for (int i = 6; i < 10; ++i) {
        yellow_players.push_back(domain->getPlayers()[i]);
    }

    is_playing.reset(new sspIsPlaying());
    is_playing->setName("Yellow is playing");
    is_playing->setPlayers(yellow_players);
    domain->getConditionals().push_back(is_playing);

    is_not_playing.reset(new sspNot());
    is_not_playing->setName("Yellow is not playing");
    is_not_playing->setOperand(is_playing);
    domain->getConditionals().push_back(is_not_playing);

    // Yellow on

    file_str.reset(new sspSimpleString());
    file_str->setString("yellowOn.evt");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString());
    full_path->setName("Yellow-on path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    evt_player.reset(new sspMidiEventPlayer());
    evt_player->setName("Yellow-on");
    evt_player->setFilepath(full_path);
    domain->getPlayers().push_back(evt_player);

    on_task.reset(new sspPlayTask());
    on_task->setName("Yellow-on");
    on_task->setCondition(domain->getConditionals()[0]);
    on_task->setVolumeFactor(domain->getValues()[1]);
    on_task->setPlayer(evt_player);
    on_task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(on_task);

    // Yellow off

    file_str.reset(new sspSimpleString());
    file_str->setString("yellowOff.evt");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString());
    full_path->setName("Yellow-off path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    evt_player.reset(new sspMidiEventPlayer());
    evt_player->setName("Yellow-off");
    evt_player->setFilepath(full_path);
    domain->getPlayers().push_back(evt_player);

    off_task.reset(new sspPlayTask());
    off_task->setName("Yellow-off");
    off_task->setCondition(domain->getConditionals()[6]);
    off_task->setVolumeFactor(domain->getValues()[1]);
    off_task->setPlayer(evt_player);
    off_task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(off_task);

    // Add neon tasks to Yellow play task events

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(on_task);
        msg.setTime(domain->getValues()[0]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[1]);

    msglist.reset(new sspMessageList());
    msglist->add(std::move(msg_recv));

    on_msg.reset(new sspConditionalMsgList());
    on_msg->add(domain->getConditionals()[0], msglist);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(off_task);
        msg.setTime(domain->getValues()[0]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[1]);

    msglist.reset(new sspMessageList());
    msglist->add(std::move(msg_recv));

    off_msg.reset(new sspConditionalMsgList());
    off_msg->add(domain->getConditionals()[6], msglist);

    for (int i = 6; i < 10; ++i) {
        auto& yellow_task = domain->getPlaytasks()[i];
        yellow_task->setMessageList(sspPlayTask::Messages::Start, on_msg);
        yellow_task->setMessageList(sspPlayTask::Messages::End, off_msg);
    }

    // Red layer

    sspWeakVector<sspPlayer> red_players;
    for (int i = 10; i < 15; ++i) {
        red_players.push_back(domain->getPlayers()[i]);
    }

    is_playing.reset(new sspIsPlaying());
    is_playing->setName("Red is playing");
    is_playing->setPlayers(red_players);
    domain->getConditionals().push_back(is_playing);

    is_not_playing.reset(new sspNot());
    is_not_playing->setName("Red is not playing");
    is_not_playing->setOperand(is_playing);
    domain->getConditionals().push_back(is_not_playing);

    // Red on

    file_str.reset(new sspSimpleString());
    file_str->setString("redOn.evt");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString());
    full_path->setName("Red-on path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    evt_player.reset(new sspMidiEventPlayer());
    evt_player->setName("Red-on");
    evt_player->setFilepath(full_path);
    domain->getPlayers().push_back(evt_player);

    on_task.reset(new sspPlayTask());
    on_task->setName("Red-on");
    on_task->setCondition(domain->getConditionals()[0]);
    on_task->setVolumeFactor(domain->getValues()[1]);
    on_task->setPlayer(evt_player);
    on_task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(on_task);

    // Red off

    file_str.reset(new sspSimpleString());
    file_str->setString("redOff.evt");
    file_str->setName(file_str->getString());
    domain->getStrings().push_back(file_str);

    concat_strings[1] = file_str;

    full_path.reset(new sspConcatString());
    full_path->setName("Red-off path");
    full_path->setStrings(concat_strings);
    domain->getStrings().push_back(full_path);

    evt_player.reset(new sspMidiEventPlayer());
    evt_player->setName("Red-off");
    evt_player->setFilepath(full_path);
    domain->getPlayers().push_back(evt_player);

    off_task.reset(new sspPlayTask());
    off_task->setName("Red-off");
    off_task->setCondition(domain->getConditionals()[8]);
    off_task->setVolumeFactor(domain->getValues()[1]);
    off_task->setPlayer(evt_player);
    off_task->setPriority(sspPlayTask::Priority::Cancel);
    domain->getPlaytasks().push_back(off_task);

    // Add neon tasks to Red play task events

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(on_task);
        msg.setTime(domain->getValues()[0]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[1]);

    msglist.reset(new sspMessageList());
    msglist->add(std::move(msg_recv));

    on_msg.reset(new sspConditionalMsgList());
    on_msg->add(domain->getConditionals()[0], msglist);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(off_task);
        msg.setTime(domain->getValues()[0]);
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[1]);

    msglist.reset(new sspMessageList());
    msglist->add(std::move(msg_recv));

    off_msg.reset(new sspConditionalMsgList());
    off_msg->add(domain->getConditionals()[8], msglist);

    for (int i = 6; i < 10; ++i) {
        auto& yellow_task = domain->getPlaytasks()[i];
        yellow_task->setMessageList(sspPlayTask::Messages::Start, on_msg);
        yellow_task->setMessageList(sspPlayTask::Messages::End, off_msg);
    }
}

void Realfag::buildStartList(sspDomainData* domain)
{
    auto msglist = std::make_shared<sspMessageList>();

    // Init

    auto msg_recv = std::make_unique<sspMessageWithReceiver>();
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[15]);
        msg.setTime(domain->getValues()[0]);   // Start immediately
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[1]);
    msglist->add(std::move(msg_recv));

    // Lokkerop

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[3]);
        msg.setTime(domain->getValues()[1]);   // Start after 1 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);
    msglist->add(std::move(msg_recv));

    // Sildring1

    auto start_val = std::make_shared<sspBasicValue>();
    start_val->setName("216");
    start_val->setValue(216);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[4]);
        msg.setTime(start_val);   // Start after 216 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);
    msglist->add(std::move(msg_recv));

    // Drypping1

    start_val.reset(new sspBasicValue());
    start_val->setName("403");
    start_val->setValue(403);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[1]);
        msg.setTime(start_val);   // Start after 403 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);
    msglist->add(std::move(msg_recv));

    // Bellnoise

    start_val.reset(new sspBasicValue());
    start_val->setName("621");
    start_val->setValue(621);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[0]);
        msg.setTime(start_val);   // Start after 621 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);
    msglist->add(std::move(msg_recv));

    // Smalband1

    start_val.reset(new sspBasicValue());
    start_val->setName("715");
    start_val->setValue(715);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[5]);
        msg.setTime(start_val);   // Start after 715 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);
    msglist->add(std::move(msg_recv));

    // Klokker

    start_val.reset(new sspBasicValue());
    start_val->setName("814");
    start_val->setValue(814);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[2]);
        msg.setTime(start_val);   // Start after 814 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);
    msglist->add(std::move(msg_recv));

    // Hardkort05

    start_val.reset(new sspBasicValue());
    start_val->setName("518");
    start_val->setValue(518);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[6]);
        msg.setTime(start_val);   // Start after 518 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[3]);
    msglist->add(std::move(msg_recv));

    // Jegerpling15

    start_val.reset(new sspBasicValue());
    start_val->setName("690");
    start_val->setValue(690);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[7]);
        msg.setTime(start_val);   // Start after 690 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[3]);
    msglist->add(std::move(msg_recv));

    // Sintkort

    start_val.reset(new sspBasicValue());
    start_val->setName("835");
    start_val->setValue(835);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[8]);
        msg.setTime(start_val);   // Start after 835 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[3]);
    msglist->add(std::move(msg_recv));

    // Smalband2

    start_val.reset(new sspBasicValue());
    start_val->setName("351");
    start_val->setValue(351);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[9]);
        msg.setTime(start_val);   // Start after 351 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[3]);
    msglist->add(std::move(msg_recv));

    // Drypping2

    start_val.reset(new sspBasicValue());
    start_val->setName("142");
    start_val->setValue(142);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[10]);
        msg.setTime(start_val);   // Start after 142 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[4]);
    msglist->add(std::move(msg_recv));

    // Oererens30

    start_val.reset(new sspBasicValue());
    start_val->setName("429");
    start_val->setValue(429);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[11]);
        msg.setTime(start_val);   // Start after 429 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[4]);
    msglist->add(std::move(msg_recv));

    // Sildring2

    start_val.reset(new sspBasicValue());
    start_val->setName("542");
    start_val->setValue(542);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[12]);
        msg.setTime(start_val);   // Start after 542 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[4]);
    msglist->add(std::move(msg_recv));

    // Smaafugl

    start_val.reset(new sspBasicValue());
    start_val->setName("774");
    start_val->setValue(774);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[13]);
        msg.setTime(start_val);   // Start after 774 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[4]);
    msglist->add(std::move(msg_recv));

    // Solstraale

    start_val.reset(new sspBasicValue());
    start_val->setName("313");
    start_val->setValue(313);
    domain->getValues().push_back(start_val);

    msg_recv.reset(new sspMessageWithReceiver());
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTask(domain->getPlaytasks()[14]);
        msg.setTime(start_val);   // Start after 313 second
        msg.setType(sspMessage::Type::Load);
    }
    msg_recv->setReceiver(domain->getTimelines()[4]);
    msglist->add(std::move(msg_recv));

    auto startlist = domain->getStartList();
    startlist->add(domain->getConditionals()[0], msglist);
}

void Realfag::buildTriggerList(sspDomainData* domain)
{
	// The trigger list is used to send messages to the timeline when a condition changes state. 
    // In this case, we want to mute the bass audio stream when the minute is greater than 15, 
    // and unmute it when the minute is less than 15.

    auto trigger_unmute = std::make_shared<sspTrigger>();
    trigger_unmute->setName("Trigger unmute");
    trigger_unmute->setConditional(domain->getConditionals()[2]);
    trigger_unmute->setChange(sspTrigger::Trigger::True);
    domain->getConditionals().push_back(trigger_unmute);

    auto trigger_mute = std::make_shared<sspTrigger>();
    trigger_mute->setName("Trigger mute");
    trigger_mute->setConditional(domain->getConditionals()[2]);
    trigger_mute->setChange(sspTrigger::Trigger::False);
    domain->getConditionals().push_back(trigger_mute);

    auto fade_time = std::make_shared<sspBasicValue>();
    fade_time->setName("5");
    fade_time->setValue(5);
    domain->getValues().push_back(fade_time);

    // Mute message
    auto msg_recv = std::make_unique<sspMessageWithReceiver>();
    {
        sspMessage& msg = msg_recv->getMessage();
        msg.setTime(fade_time);
        msg.setType(sspMessage::Type::Mute);
    }
    msg_recv->setReceiver(domain->getTimelines()[2]);

    auto msglist = std::make_shared<sspMessageList>();
    msglist->add(std::move(msg_recv));

    auto mute_msglist = std::make_shared<sspConditionalMsgList>();
    mute_msglist->add(domain->getConditionals()[0], msglist);

    auto trigger_list = domain->getTriggerList();
    trigger_list->add(trigger_mute, mute_msglist);

    // Unmute message
	msg_recv.reset(new sspMessageWithReceiver());
	{
		sspMessage& msg = msg_recv->getMessage();
		msg.setTime(fade_time);
		msg.setType(sspMessage::Type::Unmute);
	}
	msg_recv->setReceiver(domain->getTimelines()[2]);

    msglist.reset(new sspMessageList());
	msglist->add(std::move(msg_recv));

    auto unmute_msglist = std::make_shared<sspConditionalMsgList>();
    unmute_msglist->add(domain->getConditionals()[0], msglist);

    trigger_list->add(trigger_unmute, unmute_msglist);
}

void Realfag::buildUserOutput(sspDomainData* domain)
{
    domain->getOutputValues().push_back(domain->getValues()[2]);
    domain->getOutputValues().push_back(domain->getValues()[3]);
    domain->getOutputValues().push_back(domain->getValues()[4]);
    domain->getOutputValues().push_back(domain->getValues()[5]);
}
