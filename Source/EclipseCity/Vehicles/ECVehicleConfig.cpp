// Copyright Eclipse City Project. All Rights Reserved.

#include "Vehicles/ECVehicleConfig.h"

#include "WheeledVehicleMovementComponent4W.h"
#include "WheeledVehicleWheel.h"

void UECVehicleConfig::ApplyTo(UWheeledVehicleMovementComponent4W* Movement) const
{
	if (!Movement)
	{
		return;
	}

	// ---- Chassis ----
	Movement->Mass = MassKg;
	Movement->InertiaTensorScale = InertiaTensorScale;

	// ---- Engine ----
	Movement->EngineSetup.MaxTorque = MaxEngineTorque;
	Movement->EngineSetup.MaxRPM = MaxEngineRPM;
	Movement->EngineSetup.EngineIdleRPM = EngineIdleRPM;
	Movement->EngineSetup.TorqueCurve = TorqueCurve;

	// ---- Transmission ----
	Movement->TransmissionSetup.bAutoGears = bAutomaticGears;
	Movement->TransmissionSetup.FinalRatio = FinalDriveRatio;
	Movement->TransmissionSetup.ForwardGearRatios = ForwardGearRatios;
	Movement->TransmissionSetup.ReverseGearRatios = ReverseGearRatios;
	Movement->TransmissionSetup.ChangeUpRPM = ChangeUpRPM;
	Movement->TransmissionSetup.ChangeDownRPM = ChangeDownRPM;
	Movement->TransmissionSetup.TransmissionEfficiency = TransmissionEfficiency;

	// ---- Steering ----
	Movement->SteeringSetup.SteerSpeed = SteerSpeed;
	Movement->SteeringSetup.SteeringCurve = SteeringCurve;

	// ---- Aero ----
	Movement->DragCoefficient = DragCoefficient;
	Movement->DownforceCoefficient = DownforceCoefficient;

	// ---- Wheels ----
	Movement->WheelSetups.Reset();
	for (const FECCarWheelSetup& Src : WheelSetups)
	{
		FWheelSetup& Dst = Movement->WheelSetups.AddDefaulted_GetRef();
		Dst.WheelClass = Src.WheelClass;
		Dst.BoneName = Src.BoneName;
		Dst.AdditionalLocation = Src.AdditionalOffset;
	}
}
