import ROOT
import numpy as np
import argparse


def parse_hepmc(filename):
    """Parses HEPMC file and returns lists of particles and events."""
    events = []
    with open(filename, 'r') as file:
        lines = file.readlines()

    current_event = []
    for line in lines:
        if line.startswith('E'):
            if current_event:
                events.append(current_event)
                current_event = []
        elif line.startswith('P'):
            parts = line.split()
            if len(parts) >= 10:
                particle_data = {
                    'id': int(parts[1]),
                    'mother': int(parts[2]),
                    'pdg': int(parts[3]),
                    'px': float(parts[4]),
                    'py': float(parts[5]),
                    'pz': float(parts[6]),
                    'e': float(parts[7]),
                    'm': float(parts[8]),
                    'status': int(parts[9])
                }
                current_event.append(particle_data)
    if current_event:
        events.append(current_event)

    return events


def write_root_file(events, output_filename):
    """Writes the events data to a ROOT file."""
    root_file = ROOT.TFile(output_filename, "RECREATE")
    tree = ROOT.TTree("Tree", "Events from HEPMC")

    # Create branches
    
    px_branch = ROOT.std.vector('double_t')()
    py_branch = ROOT.std.vector('double_t')()
    pz_branch = ROOT.std.vector('double_t')()
    e_branch = ROOT.std.vector('double_t')()
    m_branch = ROOT.std.vector('double_t')()
    id_branch = ROOT.std.vector('int')()
    pdg_branch = ROOT.std.vector('int')()
    eventsize = np.zeros(1, dtype=int)
    status_branch = ROOT.std.vector('int')()
    mother_branch = ROOT.std.vector('int')()
    
    

    
    tree.Branch('px', px_branch)
    tree.Branch('py', py_branch)
    tree.Branch('pz', pz_branch)
    tree.Branch('E', e_branch)
    tree.Branch('m', m_branch)
    tree.Branch('id', id_branch)
    tree.Branch('pdg', pdg_branch)
    tree.Branch('eventsize', eventsize, 'eventsize/I')
    tree.Branch('status', status_branch)
    tree.Branch('mother', mother_branch)
    
    

    # Fill tree
    for event in events:
        id_branch.clear()
        pdg_branch.clear()
        px_branch.clear()
        py_branch.clear()
        pz_branch.clear()
        e_branch.clear()
        m_branch.clear()
        mother_branch.clear()
        status_branch.clear()

        eventsize[0] = len(event)  # Store the number of particles in the event

        for particle in event:
            id_branch.push_back(particle['id'])
            pdg_branch.push_back(particle['pdg'])
            px_branch.push_back(particle['px'])
            py_branch.push_back(particle['py'])
            pz_branch.push_back(particle['pz'])
            e_branch.push_back(particle['e'])
            m_branch.push_back(particle['m'])
            mother_branch.push_back(particle['mother'])
            status_branch.push_back(particle['status'])

        tree.Fill()

    root_file.Write()
    root_file.Close()


def main():
    parser = argparse.ArgumentParser(description="Convert HEPMC file to ROOT file.")
    parser.add_argument('input_file', type=str, help="Path to the input HEPMC file")
    parser.add_argument('output_file', type=str, help="Path to the output ROOT file")

    args = parser.parse_args()

    # Parse HEPMC file
    print(f"Parsing HEPMC file: {args.input_file}")
    events = parse_hepmc(args.input_file)

    # Write ROOT file
    print(f"Writing ROOT file: {args.output_file}")
    write_root_file(events, args.output_file)


if __name__ == "__main__":
    main()

