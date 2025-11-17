import numpy as np
from brian2_loihi import *
# change to numpy to skip compilation time
from brian2 import *
prefs.codegen.target = 'numpy'
import networkx as nx
import matplotlib.pyplot as plt
import numpy as np
import time as time

class Network():
    def __init__(self, N):
        self.N = N
        self.sim_steps = N*2 # in a lattice graph this is the maximal path length

        # the maximal length for a path in a lattice graph is N*2,
        # which would be a path going from one corner to the one in front of.
        # Therefore the simulation needs to be a max as long as N*2 steps
        # since then the spikefront would have hit the target definitely.
        self.net_runtime = N*2 

        # target and source neuron
        # it is the number of the neuron inside the graph (counting starts at zero!).
        # To generate one of the longest possible paths do:
        self.source_neuron = N*N-1 # make pointwise mult
        self.target_neuron = 0
        self.monitor_all = None

        self.syn_connection = None
        self.net = None
        self.C = None
        self.nodes = None

    def define_graph(self, verbose=True):
        C = self.fully_connected_nxn_graph()
        self.C = C

        size_in_bytes = C.nbytes
        size_in_Kbytes = size_in_bytes/1024
        size_in_Mbytes = size_in_Kbytes/1024
        size_in_Gbytes = size_in_Mbytes/1024
        
        if verbose:
            print('Graph memory size')
            print('byte: ', size_in_bytes)
            print('Kbytes : ', size_in_Kbytes)
            print('Mbytes : ', size_in_Mbytes)
            print('Gbytes : ', size_in_Gbytes)


        # make it for indices targets versi0n for use with brian
        indices, targets = self.fully_connected_nxn_graph_it()

        size_in_bytes_indices = np.array(indices).nbytes
        size_in_Kbytes = size_in_bytes/1024
        size_in_Mbytes = size_in_Kbytes/1024
        size_in_Gbytes = size_in_Mbytes/1024

        if verbose:
            print()
            print('Graph memory size indices, targets')
            print('byte: ', size_in_bytes_indices)
            print('Kbytes : ', size_in_Kbytes)
            print('Mbytes : ', size_in_Mbytes)
            print('Gbytes : ', size_in_Gbytes)

        print("\n"*5)
        return (size_in_bytes, size_in_bytes_indices)


    def define_network(self):
        # ------------------------------
        #       Define network 
        # ------------------------------
        # how many nodes/neurons are present in the lattice Graph?
        num_nodes = self.N*self.N

        # define nodes as neurons
        neuron_nodes = LoihiNeuronGroup(
            num_nodes,
            refractory=63,      # set the refractory relatively high to prevent spiking
            threshold_v_mant=1, # 64 = 1*2**6
            decay_v=3000,       # set the voltage decay relatively high to not sum up 2 much
            decay_I=4095        # set the input to zero after every time step
        )

        # create source and target list from adjacency matrix
        sources, targets = self.fully_connected_nxn_graph_it()

        # define anti hebbian learning rule
        # this will leave a trace from the wavefront algorithm
        # inside the connection strength of the synaptic connections.
        anti_hebb_learn = 'x0*y1 - y0*x1'

        # define synapses with learning rule and proper synaptic traces
        syn_connection = LoihiSynapses(source=neuron_nodes,
                                    target=neuron_nodes,
                                    dw = anti_hebb_learn,
                                    w_exp = 0,
                                    imp_x1 = 127,
                                    tau_x1 = 10,
                                    imp_y1 = 127,
                                    tau_y1 = 10,
                                    sign_mode = synapse_sign_mode.MIXED) # could be also 2 = excitatory
        syn_connection.connect(i=sources, j=targets)
        syn_connection.w = 2 # which is 128 = 2*2**6

        self.syn_connection = syn_connection
        # let the target spike at time step t = 0
        # create a spike generator for that
        generator_target_init = LoihiSpikeGeneratorGroup(1,
                                indices=[0],
                                times=[0])

        # connect this spike generator properly
        syn_target_init = LoihiSynapses(generator_target_init,
                                        neuron_nodes,
                                        sign_mode=synapse_sign_mode.EXCITATORY)
        syn_target_init.connect(i=0, j=self.target_neuron)
        syn_target_init.w = 2


        # monitor every neuron inside the network with a spike monitor
        self.monitor_all = LoihiSpikeMonitor(neuron_nodes, record=True)

        # define a network object and add all previosly defined objects to it
        net = LoihiNetwork(neuron_nodes,
                        syn_connection,
                        generator_target_init,
                        syn_target_init,
                        self.monitor_all)
        self.net = net
        
        return net


        # This fully connected function takes useless amounts of memorys as
    # it is better to represetn hte connections via indices and target lists.
    def fully_connected_nxn_graph(self):
        """
        Creates a fully connected N x N Graph connection matrix that uses
        an insane amount of memory !
        """
        N = self.N

        # make empty matrix
        A = np.zeros((N*N,N*N), dtype=int)
        
        # make connections
        for n in range(N*N):
            # left neigbour
            if n%N > 0:
                A[n][n-1] = 1
            
            # right neigbour
            if ((n+1)/N) - int((n+1)/N) > 0:
                A[n][n+1] = 1
            
            # upper neigbour
            if n >= N:
                A[n][n-N] = 1
            
            # lower neigbour
            if n < N*N - N:
                A[n][n+N] = 1
            
        return A


    def fully_connected_nxn_graph_it(self):
        """
        Creates a fully connected N x N Graph represented as indices and targets
        """
        N = self.N
        # make lists
        indices = []
        targets = []
        
        # make connections
        for n in range(N*N):
            # left neigbour
            if n%N > 0:
                #A[n][n-1] = 1
                indices.append(n)
                targets.append(n-1)
            
            # right neigbour
            if ((n+1)/N) - int((n+1)/N) > 0:
                #A[n][n+1] = 1
                indices.append(n)
                targets.append(n+1)
            
            # upper neigbour
            if n >= N:
                #A[n][n-N] = 1
                indices.append(n)
                targets.append(n-N)
                
            
            # lower neigbour
            if n < N*N - N:
                #A[n][n+N] = 1
                indices.append(n)
                targets.append(n+N)
            
        return indices, targets

    def run_net(self, verbose = True):
        net_runtime = self.net_runtime
        if verbose:
            print('Running wavefront for ',net_runtime, ' steps')



        # -------------------------------------------
        #    Letting the net run the full runtime
        # -------------------------------------------
        # run and measure time
        start_time = time.time()
        self.net.run(net_runtime, report='text')
        SSSP_brian_network_runtime = time.time() - start_time
        if verbose:
            print('Net needed ', SSSP_brian_network_runtime, ' seconds to simulate')


        # -------------------------------------------
        #       trace back the path
        # -------------------------------------------
        # get path length
        path_length = max(self.monitor_all.t)+1 # counting starts at zero therefore add 1
        SSP_path_length_brian = path_length

        # array for the path
        SSP_path_brian = np.zeros(path_length+1, dtype=int)

        # save weights
        weights = self.syn_connection.w_clipped

        # starting point
        post_neuron = self.source_neuron

        # measure time
        start_time = time.time()

        # walk the path until destination reached
        i = 0
        SSP_path_brian[i] = post_neuron
        while post_neuron != self.target_neuron:
            
            # connections for the post_neuron in form of the weight
            connections = weights[np.where(self.syn_connection.j == post_neuron)[0]]
            
            # find the connections where the wave propagation changed the weight
            wave_walk = np.where(connections < 2)[0]
            
            # we only want to walk one path if two available choose the first one
            wave_walk = wave_walk[0]
            
            # find the presynaptic neuron of that connection
            # get all indexes with that postsyn neuron and choose the index with the right (wave_walk) connection
            conn_index = np.where(self.syn_connection.j == post_neuron)[0][wave_walk]
            
            # now we know the presyn neuron as it is at the same index in the syn.i array
            pre_neuron = self.syn_connection.i[conn_index]
            
            # we walked the path, start from the new stand point
            post_neuron = pre_neuron
            
            # update path
            i += 1
            SSP_path_brian[i] = post_neuron

        SSSP_brian_pathtracingtime = time.time() - start_time
        if verbose:
            print('path backtracing took ', SSSP_brian_pathtracingtime, ' seconds')

        self.nodes = SSP_path_brian
        if verbose:
            print('Path informations')
            print('-------')
            print('Shortest path length:', SSP_path_length_brian)
            print('Path nodes:', SSP_path_brian[::-1])
            print('Numpy backend run time:', SSSP_brian_network_runtime,'s')
            print('Path backtrace time:', SSSP_brian_pathtracingtime,'s')

        return SSSP_brian_network_runtime, SSSP_brian_pathtracingtime

    def draw_graph_and_path(self):
        # Draw the Graph and the Paths with networkx library
        G = nx.from_numpy_array(self.C)
        pos = nx.spring_layout(G)

        plt.figure(figsize=(16,14))
        subax1 = plt.subplot(121)
        nx.draw(G,pos,node_color='#000000')
        nx.draw_networkx_nodes(G,pos,nodelist=self.nodes[::-1],node_color='orange', node_size=60)

        plt.show()