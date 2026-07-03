#include "Events.h"
#include <cstring>

std::unordered_map<Facility, std::unordered_set<EventQueue*>> Events::queues;
std::mutex Events::mut;

void Events::listen(Facility facility, EventQueue* queue){
	std::lock_guard lock(mut);

	queues[facility].insert(queue);
}

void Events::unlisten(EventQueue* queue){
	std::lock_guard lock(mut);

	for(auto& pair : queues){
		pair.second.erase(queue);
	}
}

void Events::post(Facility facility, const void* data, size_t size){
	std::lock_guard lock(mut);

	auto pair = queues.find(facility);
	if(pair == queues.end()) return;

	for(auto queue : pair->second){
		queue->post(facility, data, size);
	}
}


EventQueue::EventQueue(size_t count){
	queue = xQueueCreate(count, sizeof(InternalEvent));
}

EventQueue::~EventQueue(){
	reset();
	vQueueDelete(queue);
}

bool EventQueue::get(Event& event, TickType_t timeout){
	InternalEvent internal{};

	if(!xQueueReceive(queue, &internal, timeout)) return false;

	if(internal.killPill) return false;

	event = internal.evt;
	if(event.isInline){
		event.data = event.inlineData;
	}

	return true;
}

bool EventQueue::post(Facility facility, const void* data, size_t size){
	InternalEvent event = {
		.evt = {
				.facility = facility,
				.data = nullptr,
				.inlineData = {},
				.isInline = (size <= sizeof(Event::inlineData))
		},
		.killPill = false
	};

	if(size > 0){
		if(event.evt.isInline){
			memcpy(event.evt.inlineData, data, size);
			event.evt.data = event.evt.inlineData;
		}else{
			event.evt.data = malloc(size);
			memcpy(event.evt.data, data, size);
		}
	}

	return xQueueSend(queue, &event, 0) == pdTRUE;
}

void EventQueue::reset(){
	while(uxQueueMessagesWaiting(queue) > 0){
		Event evt = {};
		get(evt, 0);
		if(!evt.isInline){
			free(evt.data);
		}
	}
}

void EventQueue::unblock(){
	InternalEvent event = {
			.killPill = true
	};

	xQueueSend(queue, &event, 0);
}
