from datetime import datetime

class Vehicle:
    def __init__(self, vehicle_number):
        self.vehicle_number = vehicle_number
        self.entry_time = datetime.now()

    def calculate_fee(self, duration_in_hours):
        return 0

    def get_type(self):
        return self.__class__.__name__.lower()

class Car(Vehicle):
    def calculate_fee(self, duration_in_hours):
        return 5 + max(0, duration_in_hours - 1) * 3

class Bike(Vehicle):
    def calculate_fee(self, duration_in_hours):
        return 3 + max(0, duration_in_hours - 1) * 2

class Truck(Vehicle):
    def calculate_fee(self, duration_in_hours):
        return 10 + max(0, duration_in_hours - 1) * 7

class ParkingSlot:
    def __init__(self, slot_id):
        self.slot_id = slot_id
        self.is_occupied = False
        self.vehicle = None

    def assign_vehicle(self, vehicle):
        self.vehicle = vehicle
        self.is_occupied = True

    def free_slot(self):
        self.vehicle = None
        self.is_occupied = False

class ParkingLot:
    def __init__(self, levels, slots_per_level):
        self.slots = {}
        for level in range(levels):
            for slot in range(slots_per_level):
                slot_id = f"L{level+1}-S{slot+1}"
                self.slots[slot_id] = ParkingSlot(slot_id)

    def display_available_slots(self):
        available = [s.slot_id for s in self.slots.values() if not s.is_occupied]
        print("Available Slots:", available)
        return available

    def find_free_slot(self):
        for slot in self.slots.values():
            if not slot.is_occupied:
                return slot
        return None

    def park_vehicle(self, vehicle):
        slot = self.find_free_slot()
        if slot:
            slot.assign_vehicle(vehicle)
            print(f"Vehicle {vehicle.vehicle_number} ({vehicle.get_type()}) parked at {slot.slot_id}")
            return slot
        else:
            print("Parking Lot is Full!")
            return None

    def remove_vehicle(self, slot_id):
        slot = self.slots.get(slot_id)
        if slot and slot.is_occupied:
            exit_time = datetime.now()
            duration_in_hours = (exit_time - slot.vehicle.entry_time).seconds // 3600 + 1
            fee = slot.vehicle.calculate_fee(duration_in_hours)
            print(f"Vehicle {slot.vehicle.vehicle_number} removed from {slot_id}")
            print("Total Fee: $", fee)
            slot.free_slot()
        else:
            print("Invalid slot or slot already empty!")

class ParkingManager:
    def __init__(self):
        self.lot = ParkingLot(levels=2, slots_per_level=3)

    def enter_vehicle(self):
        v_type = input("Enter vehicle type (car/bike/truck): ").strip().lower()
        number = input("Enter vehicle number: ").strip()
        
        if v_type == "car":
            vehicle = Car(number)
        elif v_type == "bike":
            vehicle = Bike(number)
        elif v_type == "truck":
            vehicle = Truck(number)
        else:
            print("Invalid vehicle type!")
            return
        
        self.lot.park_vehicle(vehicle)

    def exit_vehicle(self):
        slot_id = input("Enter slot ID to remove vehicle: ").strip()
        self.lot.remove_vehicle(slot_id)
def main():
    manager = ParkingManager()
    while True:
        print("\n------ Smart Parking System ------")
        print("1. Park Vehicle")
        print("2. Remove Vehicle")
        print("3. Show Available Slots")
        print("4. Exit Program")
        choice = input("Enter your choice (1-4): ").strip()

        if choice == '1':
            manager.enter_vehicle()
        elif choice == '2':
            manager.exit_vehicle()
        elif choice == '3':
            manager.lot.display_available_slots()
        elif choice == '4':
            print("Exiting program. Goodbye!")
            break
        else:
            print("Invalid choice. Try again.")

if __name__ == "__main__":
    main()
