# 🚗 Car Service Center Simulation

## Overview

**Car Service Center Simulation** is a C++ application that models the day-to-day operation of a car service center. It follows cars through the service process—from arrival and diagnosis to waiting for the required service, being assigned to an available service bay, and finally completing or cancelling their service.

The simulation uses discrete time steps to coordinate incoming cars, appointments, queues, service bays, and service operations. It was developed as a team project for the Data Structures course at the Faculty of Engineering, Cairo University.

## How It Works

1. **Arrival:** Cars enter the center according to their arrival or appointment times.
2. **Diagnosis:** Each car is diagnosed to determine the services it requires.
3. **Waiting and scheduling:** Cars are organized and scheduled according to their status and service requirements.
4. **Service allocation:** Cars are assigned to available bays when the necessary resources are free.
5. **Service execution:** The simulation tracks the work performed and the time spent in service.
6. **Completion and reporting:** Cars leave the active workflow when their service is completed or their request is cancelled, and the simulation records performance statistics.

## Main Features

- **Multiple service types:** Diagnosis, mechanical service, electrical service, and washing.
- **Appointment management:** Handles scheduled arrivals and different arrival statuses.
- **Dynamic scheduling:** Manages early, on-time, and late cars, including rescheduling and cancellation scenarios.
- **Service bay management:** Coordinates waiting cars and available bays.
- **Remote Rescue Unit:** Handles remote service requests, allocates available rescue bays, and tracks rescue trips and travel time.
- **Performance statistics:** Reports waiting and service times, bay utilization, cancellation and rescheduling information, and rescue-related statistics.
- **Simulation modes:** Supports interactive and silent execution modes.

## Simulation Results

At the end of a run, the simulation produces a report describing car activity and overall center performance. Depending on the scenario, the report includes:

- Car arrival, service, and completion information.
- Waiting and service durations.
- Completed and cancelled cars.
- Average waiting and service times.
- Service bay utilization.
- Scheduling, cancellation, rescheduling, and remote rescue statistics.

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- Data Structures and Algorithms
- Visual Studio
- Git and GitHub

## Project Objective

The goal of the project is to model a realistic service-center workflow while applying programming and data-structure concepts to scheduling, resource allocation, event handling, and performance analysis.

## Project Context

A team project developed for the Data Structures course at the Faculty of Engineering, Cairo University.

---

Repository: https://github.com/abdelrhmnnsayed/Car-Service-Center
