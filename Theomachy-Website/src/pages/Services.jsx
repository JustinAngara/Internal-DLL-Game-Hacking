import styled from 'styled-components';
import { services } from '../data/services.js';
import SectionHeading from '../components/SectionHeading.jsx';
import ServiceColumn from '../components/ServiceColumn.jsx';

const byGroup = (group) => services.filter((s) => s.group === group);

const Page = styled.section`
  padding-top: var(--sp-2);
`;

const Columns = styled.div`
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: var(--sp-8);
  margin-top: var(--sp-6);
  align-items: start;

  @media (max-width: 52rem) {
    grid-template-columns: 1fr;
    gap: var(--sp-7);
  }
`;

const Misc = styled.div`
  margin-top: var(--sp-8);
  padding-top: var(--sp-7);
  border-top: 1px solid var(--line);
`;

const Services = () => {
  const cheat = byGroup('cheat');
  const anticheat = byGroup('anticheat');
  const misc = byGroup('misc');

  return (
    <Page>
      <SectionHeading
        eyebrow="The services"
        title="Two sides, and the parts that serve both."
        lede="The cheat delivery line on one side, the anti-cheat on the other — plus the tooling and kernel work that sits between them. Follow any entry for how it works."
        as="h1"
      />

      <Columns>
        <ServiceColumn
          tone="attack"
          label="Attack"
          subtitle="The cheat"
          services={cheat}
        />
        <ServiceColumn
          tone="defense"
          label="Defense"
          subtitle="The anti-cheat"
          services={anticheat}
        />
      </Columns>

      {misc.length > 0 && (
        <Misc>
          <ServiceColumn
            tone="misc"
            label="Misc"
            subtitle="Tooling & kernel"
            services={misc}
            wide
          />
        </Misc>
      )}
    </Page>
  );
};

export default Services;
